/**
 ******************************************************************************
 * @file		: soft_timers_prv.h
 * @brief		: Soft timers private header
 *
 * Created on	: 2022
 * Author		: frank75
 * Email		: frank75@interia.pl
 *
 ******************************************************************************
 */

#ifndef PK_SOFT_TIMERS_SOFT_TIMERS_PRV_H_
#define PK_SOFT_TIMERS_SOFT_TIMERS_PRV_H_

#define MAX_TIMERS 3

typedef struct soft_timer
{
	volatile uint16_t ticks;
	uint8_t enabled;
	uint16_t interval;
	void (*soft_timer_callback)( struct soft_timer *stimer );
} stimer_t;

#endif /* PK_SOFT_TIMERS_SOFT_TIMERS_PRV_H_ */
