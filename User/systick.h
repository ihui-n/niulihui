/**
 * systick.h - Non-blocking millisecond time base using SysTick interrupt.
 *
 * SysTick_Handler (in stm32f10x_it.c) calls SysTick_IncTick() every 1 ms.
 * The main loop reads SysTick_GetTick() for timing -> no blocking delay.
 */
#ifndef __SYSTICK_H
#define __SYSTICK_H

#include "stm32f10x.h"

void     SysTick_Init(void);       /* configure 1 ms interrupt */
void     SysTick_IncTick(void);    /* called inside SysTick_Handler */
uint32_t SysTick_GetTick(void);    /* milliseconds since power-on */

#endif /* __SYSTICK_H */
