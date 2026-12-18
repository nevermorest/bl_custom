/*
 * serial_conf.h
 *
 *  Created on: Dec 11, 2026
 *      Author: morozov.na
 */

#ifndef BL_MAIN_BL_SERIAL_CONF_H_
#define BL_MAIN_BL_SERIAL_CONF_H_

/*
 *
 * CONFIGURATION DEFINES
 *
 */
//USART INCORRECT DATA RECIEVE PROCESS TIMEOUT BEFORE AUTO RESET
#define UART_SEC_TIMEOUT 5
#define UART_TIMEOUT UART_SEC_TIMEOUT*1000


//USART DEFINES
/* TODO
 * 1. SET THE READY USART FLAG AS 1 and SET THE HAURT NUMBER
 */
#define USART_READY 1	// include usart file / 0: didn't include, 1: include
#define USART_NUMBER 2	//set usart number / 1:huart1, 2:haurt2, 3:huart3

#if (USART_READY == 1)
	#if (USART_NUMBER == 1)
		#define BL_HUART huart1
	#endif

	#if (USART_NUMBER == 2)
		#define BL_HUART huart2
	#endif

	#if (USART_NUMBER == 3)
		#define BL_HUART huart3
	#endif
#endif

/*
 *
 * PROTOCOL DEFINES
 *
 */
//const defines
#define START_BYTE 0x30
#define BUFF_LEN 140

//control commands
#define BL_AWAIT 0x01
#define MEM_ERASE 0x02
#define MEM_WRITE 0x03
#define SW_RESET 0x04

#endif /* BL_MAIN_BL_SERIAL_CONF_H_ */
