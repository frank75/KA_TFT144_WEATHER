/*
 * utils.h
 *
 *  Created on: Sep 12, 2025
 *      Author: frank75
 */

#ifndef UTILS_UTILS_H_
#define UTILS_UTILS_H_

#include "PK_Soft_Timers/soft_timers.h"


void Info_Text();
void Demo_Text();

float Get_Temperatura();

void timer_sensors(stimer_t *stmr);
void timer_tft(stimer_t *stmr);

#endif /* UTILS_UTILS_H_ */
