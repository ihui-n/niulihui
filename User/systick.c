/**
 * systick.c - Non-blocking millisecond time base.
 */
#include "systick.h"

static volatile uint32_t s_tick = 0U;

void SysTick_Init(void)
{
    /* SystemCoreClock / 1000 -> 1 ms period, interrupt enabled */
    SysTick_Config(SystemCoreClock / 1000UL);
}

void SysTick_IncTick(void)
{
    s_tick++;
}

uint32_t SysTick_GetTick(void)
{
    return s_tick;
}
