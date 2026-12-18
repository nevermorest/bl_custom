/*
 * serial_main.h
 *
 *  Created on: Dec 11, 2026
 *      Author: morozov.na
 */

#ifndef BL_MAIN_SERIAL_SERIAL_MAIN_H_
#define BL_MAIN_SERIAL_SERIAL_MAIN_H_

#include "serial_conf.h"
#include "bl_main.h"
#include "bl_conf.h"
#include "main.h"
#include "string.h"

#if (USART_READY == 1)
#include"usart.h"
#endif

typedef enum{
	IDLE = 0,
	HEAD_RECV,
	LENGTH_RECV,
	XOR_CHECK
} uart_state;

typedef struct{
	uint16_t totalLen;
	uint8_t length;
	uint8_t cmd;
	uint8_t checkXor;
	uint8_t rx_buff[BUFF_LEN];
} struct_cmd;



void serial_data_process();


#endif /* BL_MAIN_SERIAL_SERIAL_MAIN_H_ */
