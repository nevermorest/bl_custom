/*
 * bl_main.c
 *
 *  Created on: Dec 11, 2026
 *      Author: morozov.na
 */
#include "bl_main.h"

static bl_state blState = GO_WAIT_STATE;

pFunction Jump_To_Application;
uint32_t JumpAddress;

uint8_t GetPageFromAddr(){
#if defined(FLASH_TYPEERASE_PAGES)
	return (START_FIRM_ADDR - FLASH_BASE) / FLASH_PAGE_SIZE;
#else
	return 0;
#endif
}

void bl_set_await_load(void){
	//set bl in await load process end state
	blState = GO_AWAIT_LOAD_STATE;
}
void bl_await_load(void){
	if(blState == GO_AWAIT_LOAD_STATE){

		return;
	}
	//if timeout check is correct
	if(HAL_GetTick() > BL_TIMEOUT && blState == GO_WAIT_STATE){
		/*
		 * time is out, check firmware state
		 */
		blState = GO_CHECK_STATE;
	}

	if(blState == GO_CHECK_STATE){
		uint32_t app_msp = *(__IO uint32_t*) START_FIRM_ADDR;
        if ((app_msp < RAM_START_ADDR) || (app_msp > RAM_END_ADDR)) {
        	//NVIC_SystemReset();
            blState = GO_AWAIT_LOAD_STATE;
            return;
        }

		HAL_RCC_DeInit();
		HAL_DeInit();

    	SysTick->CTRL = 0;//to turn off the systick
    	SysTick->LOAD = 0;
    	SysTick->VAL = 0;

    	__disable_irq();


		JumpAddress = *(__IO uint32_t*) (START_FIRM_ADDR + 4);
		Jump_To_Application = (pFunction) JumpAddress;

		__set_MSP(*(__IO uint32_t*) START_FIRM_ADDR);
		Jump_To_Application();
		//NVIC_SystemReset();
	}

}
