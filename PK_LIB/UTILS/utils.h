/**
 ******************************************************************************
 * @file		: utils.h
 * @brief		: Utilities functions
 *
 * Created on	: Sep 12, 2025
 * Author		: frank75
 * Email		: frank75@interia.pl
 *
 ******************************************************************************
 */

#ifndef UTILS_UTILS_H_
#define UTILS_UTILS_H_

#include "PK_Soft_Timers/soft_timers.h"

void Info_Text_Hagl();
void Info_Text_GFX();

void Demo_Text();

void Sensors_Init();

void Timer_Sensors( stimer_t *stmr );
void Timer_TFT( stimer_t *stmr );

#endif /* UTILS_UTILS_H_ */
