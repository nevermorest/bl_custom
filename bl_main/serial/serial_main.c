/*
 * serial_main.c
 *
 *  Created on: Dec 11, 2026
 *      Author: morozov.na
 */

/*
 * private includes
 */
#include "serial_main.h"


/*
 * private variables
 */
static uart_state uartState = IDLE;
static struct_cmd uartPacket;


/*
 * private functions
 */
static void serial_check_timeout(void);
static void serial_recv_data(uint8_t *);
static void FLASH_Program(uint32_t, uint64_t);
static uint8_t FLASH_ErSpace(FLASH_EraseInitTypeDef*);
static void firm_WrData(void);
static uint8_t flash_Erase(void);
static void dev_reset(void);
static void serial_execute_command(void);
static void send_ack(uint8_t st);


/*
 * main function declaration
 */
static uint8_t FLASH_ErSpace(FLASH_EraseInitTypeDef* pEraseConf){
	uint32_t err;
	uint8_t status;
	status = HAL_FLASHEx_Erase((FLASH_EraseInitTypeDef *) pEraseConf, &err);
	return status;
}


static void FLASH_Program(uint32_t addr, uint64_t data){
#if defined(FLASH_TYPEPROGRAM_HALFWORD)
	uint16_t halfData = (uint16_t)(data & 0xFFFF);
	HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD, addr, halfData);

#elif defined(FLASH_TYPEPROGRAM_DOUBLEWORD)
	HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD, addr, data);

#else
	return;

#endif
}

static void send_ack(uint8_t st){
	uint8_t tmp[2];
	if(st == 1){
		tmp[0] = 'o';
		tmp[1] = 'k';
	}else{
		tmp[0] = 'n';
		tmp[1] = 'o';
	}

	HAL_UART_Transmit(&BL_HUART, tmp, 2, 100);
}

static void dev_reset(void){
	HAL_FLASH_Lock();
	NVIC_SystemReset();
	while(1);
}

static uint8_t flash_Erase(void){
	FLASH_EraseInitTypeDef EraseConfig = {0};

	HAL_FLASH_Unlock();

#if defined(FLASH_TYPEERASE_SECTORS)
	EraseConfig.Banks = 0;
	EraseConfig.TypeErase = FLASH_TYPEERASE_SECTORS;
	EraseConfig.VoltageRange = FLASH_VOLTAGE_RANGE;

    uint32_t totalSectorsToErase = FIRM_MIN_SIZE_KB / SECTOR_SIZE_KB;
    if(totalSectorsToErase <= 0){
    	totalSectorsToErase = 1;
    }
    uint32_t startSector = START_SECTOR;

    for (uint32_t i = 0; i < totalSectorsToErase; i++) {
        EraseConfig.Sector = startSector + i;
        EraseConfig.NbSectors = 1;

        if(FLASH_ErSpace(&EraseConfig) != HAL_OK){
        	return HAL_ERROR;
        }
    }

#elif defined(FLASH_TYPEERASE_PAGES)
    EraseConfig.Banks = FLASH_BANK_1;
	EraseConfig.TypeErase = FLASH_TYPEERASE_PAGES;

    uint32_t totalPagesToErase = FIRM_MIN_SIZE_KB / PAGE_SIZE_KB;
    if(totalPagesToErase <= 0){
    	totalPagesToErase = 1;
    }

    uint32_t startPage = GetPageFromAddr(START_FIRM_ADDR);

    for (uint32_t i = 0; i < totalPagesToErase; i++) {
        EraseConfig.Page = startPage + i;
        EraseConfig.NbPages = 1;

        if(FLASH_ErSpace(&EraseConfig) != HAL_OK){
        	return HAL_ERROR;
        }
    }

#else
#error "No erase configuration define"
#endif

    return HAL_OK;
}

static void firm_WrData(void){
//	HAL_FLASH_Unlock();
	uint32_t addr = 0;
	addr |= (uint32_t)uartPacket.rx_buff[0]<<24;
	addr |= (uint32_t)uartPacket.rx_buff[1]<<16;
	addr |= (uint32_t)uartPacket.rx_buff[2]<<8;
	addr |= (uint32_t)uartPacket.rx_buff[3]<<0;
	uint8_t len = uartPacket.length - 5;
	uint8_t *data = &uartPacket.rx_buff[4];

	if(len != 128){
			for(uint8_t i = 0; i < 128 - len; i++){
				data[len + i] = 0xFF;
			}
		}

#if defined(FLASH_TYPEPROGRAM_HALFWORD)
	for(uint8_t i = 0; i < len; i+=2){
		FLASH_Program(START_FIRM_ADDR + addr + i, (data[i+1]<<8 | data[i]));
	}

#elif 	defined(FLASH_TYPEPROGRAM_DOUBLEWORD)

	for(uint8_t i = 0; i < len; i+=8){
		uint64_t value = 0;
		memcpy(&value, &data[i], 8);
		FLASH_Program(START_FIRM_ADDR + addr + i, value);
	}

//	HAL_FLASH_Lock();
#endif
}

static void serial_execute_command(void){
	switch(uartPacket.cmd){
		case(BL_AWAIT):
			bl_set_await_load();
		break;

		case(MEM_ERASE):
			if(flash_Erase() != HAL_OK){
				send_ack(0);
			}else{
				send_ack(1);
			}
		break;

		case(MEM_WRITE):
			firm_WrData();
		break;

		case(SW_RESET):
			dev_reset();

		break;

	}
}

static void serial_check_timeout(void){
	static uint8_t startTimer = 0;
	static uint32_t startTime = 0;

	if(uartState != IDLE){
		if(startTimer == 0){
			startTimer = 1;
			startTime = HAL_GetTick();
		}
		//mb need here check the value operation overflow
		if(HAL_GetTick() - startTime > UART_TIMEOUT){
			uartState = IDLE;
		}
	}else{
		startTimer = 0;
		startTime = 0;
	}
}

void serial_recv_data(uint8_t* dataReady){
#if(USART_READY == 1)

	if(__HAL_UART_GET_FLAG(&BL_HUART, UART_FLAG_RXNE)){
		uint8_t rx_byte = (uint8_t)(BL_HUART.Instance->RDR & 0xFF);

		switch(uartState){
		case(IDLE):
			if(rx_byte == START_BYTE){
				memset((uint8_t*)&uartPacket, 0, sizeof(uartPacket));

				uartPacket.totalLen++;
				uartState = HEAD_RECV;
			}
		break;

		case(HEAD_RECV):
			uartPacket.length = rx_byte;
			uartPacket.totalLen++;
			uartState = LENGTH_RECV;
		break;

		case(LENGTH_RECV):

			if(uartPacket.totalLen - 2 == 0){//if the third byte
				uartPacket.cmd = rx_byte;
			}else{//recive info data
				uartPacket.rx_buff[uartPacket.totalLen - 3] = rx_byte;
			}
			uartPacket.totalLen++;
			uartPacket.checkXor += rx_byte;

			if(uartPacket.totalLen - 2 >= uartPacket.length){
				uartPacket.checkXor = ~uartPacket.checkXor;
				uartState = XOR_CHECK;
			}
		break;

		case(XOR_CHECK):
			uartPacket.totalLen++;
			if(uartPacket.checkXor == rx_byte){
				*dataReady = 1;
				uartState = IDLE;
			}else{
				*dataReady = 0;
				uartState = IDLE;
			}

		break;

		}
	}


#else
	return;
#endif
}

void serial_data_process(){
	uint8_t dataReady = 0;

	serial_recv_data(&dataReady);

	//if recv success then execute command code
	if(dataReady == 1){
		serial_execute_command();
	}
	//validate timeout and uart state
	serial_check_timeout();
}
