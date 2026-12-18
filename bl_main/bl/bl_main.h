/*
 * bl_main.h
 *
 *  Created on: Dec 11, 2026
 *      Author: morozov.na
 */

#ifndef BL_MAIN_BL_BL_MAIN_H_
#define BL_MAIN_BL_BL_MAIN_H_

#include "bl_conf.h"

typedef enum{
	GO_WAIT_STATE = 0,
	GO_CHECK_STATE,
	GO_AWAIT_LOAD_STATE
} bl_state;

typedef  void (*pFunction)(void);

uint8_t GetPageFromAddr();

void bl_set_await_load(void);

/*
 * main function which await firmware load process end
 */
void bl_await_load(void);

/*
 * set GO_CHECK_STATE bl state function
 */
void bl_set_ready(void);

#endif /* BL_MAIN_BL_BL_MAIN_H_ */
