#ifndef SOFT_TIMERS_H_
#define SOFT_TIMERS_H_

#include "main.h"

#define MAX_TIMERS 3

enum
{
	_disable,
	_enable
};

typedef struct soft_timer
{
	volatile uint16_t ticks;
	uint8_t enabled;
	uint16_t interval;
	void (*soft_timer_callback)( struct soft_timer *stimer );
} stimer_t;

void soft_timers_event( int8_t tmr_nr );

void soft_timers_init( void );
void soft_timers_update_ticks( void );

void soft_timers_timer_set( uint8_t nr, uint16_t interval, uint8_t enabled, void (*callback)( struct soft_timer *stmr ) );

void soft_timers_enable_timer( uint8_t nr );
void soft_timers_disable_timer( uint8_t nr );
void soft_timers_set_timer_interval( uint8_t nr, uint16_t interval );

#endif /* SOFT_TIMERS_H_ */
