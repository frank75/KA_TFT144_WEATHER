/**
 ******************************************************************************
 * @file		: soft_timers.h
 * @brief		: Soft timer header
 *
 * Created on	: 2022
 * Author		: frank75
 * Email		: frank75@interia.pl
 *
 * Thanks to	: based on: mirekk36
 ******************************************************************************
 */

#ifndef SOFT_TIMERS_H_
#define SOFT_TIMERS_H_

#include "main.h"
#include "soft_timers_prv.h"

void soft_timers_event( int8_t tmr_nr );

void soft_timers_init( void );
void soft_timers_update_ticks( void );

void soft_timers_timer_set( uint8_t nr, uint16_t interval, uint8_t enabled, void (*callback)( struct soft_timer *stmr ) );

void soft_timers_enable_timer( uint8_t nr );
void soft_timers_disable_timer( uint8_t nr );
void soft_timers_set_timer_interval( uint8_t nr, uint16_t interval );

#endif /* SOFT_TIMERS_H_ */
