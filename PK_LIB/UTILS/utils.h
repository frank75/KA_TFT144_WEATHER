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
void Info_Text_GFX();
void InfoToGFX(char *message, uint8_t x, uint8_t y, uint16_t color);

void Demo_Text();

void timer_sensors(stimer_t *stmr);
void timer_tft(stimer_t *stmr);

#endif /* UTILS_UTILS_H_ */
