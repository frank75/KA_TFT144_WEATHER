/**
 ******************************************************************************
 * @file		: soft_timer.c
 * @brief		: Soft timers body
 *
 * Created on	: 2022
 * Author		: frank75
 * Email		: frank75@interia.pl
 *
 * Thanks to	: based on: mirekk36
 ******************************************************************************
 */

#include "soft_timers.h"

enum
{
	disable,
	enable
};

stimer_t stimers[MAX_TIMERS];

void soft_timers_init( void )
{

}

void soft_timers_update_ticks( void )
{
	uint16_t n;

	for ( uint8_t i = 0; i < MAX_TIMERS; i++ )
	{
		n = stimers[i].ticks;

		if( n )
		{
			stimers[i].ticks = --n;
		}
	}
}

static void timers_process( stimer_t *stmr )
{
	if( !stmr->ticks )
	{
		if( stmr->soft_timer_callback )
		{
			stmr->soft_timer_callback( stmr );
		}

		stmr->ticks = stmr->interval;
	}
}

void soft_timers_timer_set( uint8_t nr, uint16_t interval, uint8_t enabled, void (*callback)( struct soft_timer *stmr ) )
{
	stimers[nr].interval = interval;
	stimers[nr].enabled = enabled;
	stimers[nr].soft_timer_callback = callback;
	stimers[nr].ticks = interval;
}

void soft_timers_enable_timer( uint8_t nr )
{
	stimers[nr].enabled = enable;
	stimers[nr].ticks = stimers[nr].interval;
}

void soft_timers_disable_timer( uint8_t nr )
{
	stimers[nr].enabled = disable;
}

void soft_timers_set_timer_interval( uint8_t nr, uint16_t interval )
{
	stimers[nr].interval = interval;
}

void soft_timers_event( int8_t tmr_nr )
{

	for ( uint8_t i = 0; i < MAX_TIMERS; i++ )
	{
		if( stimers[i].enabled )
		{
			timers_process( &stimers[i] );
		}
	}

}

