/*
 * bl_conf.h
 *
 *  Created on: Dec 11, 2026
 *      Author: morozov.na
 */

#ifndef BL_MAIN_BL_BL_CONF_H_
#define BL_MAIN_BL_BL_CONF_H_

//mc_header include
#include "main.h"

//bl timeout time after before jump on firmware
#define BL_SEC_TIMEOUT 7
#define BL_TIMEOUT BL_SEC_TIMEOUT * 1000

/*TODO
 * 1. SET THE MAIN FIRMWARE ADDRESS
 */
//FLASH PAGE USER FIRMWARE ADDR
#define START_FIRM_ADDR 0x08004000


/* TODO
 * 2. SET THE MAIN FIRMWARE ADDRESS (USE IN ERASE SECTOR OR PAGE PROCESS)
 * THE VALUE CAN BE GREATER THAN MAX FLASH SIZE EXCLUDE BOOTLOADER SIZE
 */
#define FIRM_MIN_SIZE_KB 128 //

#if defined (FIRM_MIN_SIZE_KB)
	#if FIRM_MIN_SIZE_KB < 2
		#error "FIRM_MIN_SIZE_KB must be greater than 2 and must be multiple of 2"
	#endif
#endif

//Addr for check the data was successfully write ( CHECK THE BOOT CONFIGURATION FOR IT)
#define RAM_START_ADDR 0x20000000
#define RAM_END_ADDR 0x20020000


/* TODO
 * 3. SET THE SECTOR SIZE OR THE PAGE SIZE (See the Reference Manual FLASH FUNCTIONAL DESCRIPTION)
 */
//USER HERE SECTORS WITH HIGHER SIZE, dont use the first sectors
#define SECTOR_SIZE_KB 128// kB
#define START_SECTOR 6

#define PAGE_SIZE_KB 2 // KB


#if defined(FLASH_TYPEERASE_SECTORS)
    #if SECTOR_SIZE_KB <= 16 || START_SECTOR == 0
        #error "SECTOR_SIZE_KB must be greater than 16 and must be multiple of 2"
    #endif
#elif defined(FLASH_TYPEERASE_PAGES)
    #if PAGE_SIZE_KB == 0
        #error "PAGE_SIZE_KB must be greater than 0 and must be multiple of 2"
    #endif
#else
    #error "No erase configuration define (FLASH_TYPEERASE_SECTORS or FLASH_TYPEERASE_PAGES)"
#endif



#if defined(FLASH_VOLTAGE_RANGE_3)
	#define FLASH_VOLTAGE_RANGE FLASH_VOLTAGE_RANGE_3
#else
	#define FLASH_VOLTAGE_RANGE 0x00000020U
#endif


#endif /* BL_MAIN_BL_BL_CONF_H_ */
