/**
 * timer.h - TIM2 hardware timer, 1 ms time base for the whole application.
 *
 * TIM2 is clocked from APB1 (72 MHz here). It generates an update
 * interrupt every 1 ms. The ISR lives in stm32f10x_it.c and calls
 * TIMER_IncTick(); the LED colour scheduler is also driven from that tick.
 */
#ifndef __TIMER_H
#define __TIMER_H

#include "stm32f10x.h"

void     TIMER_Init(void);
uint32_t TIMER_GetTick(void);
void     TIMER_IncTick(void);   /* called by TIM2_IRQHandler */

#endif /* __TIMER_H */
