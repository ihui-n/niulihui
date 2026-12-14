/**
 * timer.c - TIM2 1 ms time base, hardware timer driven (no SysTick).
 *
 * SystemCoreClock = 72 MHz, APB1 prescaler gives TIM2 clock = 72 MHz.
 *   Prescaler = 72 - 1  -> 72 MHz / 72 = 1 MHz (1 us per tick)
 *   Period    = 1000 - 1 -> 1 MHz / 1000 = 1 kHz (1 ms update event)
 */
#include "timer.h"

static volatile uint32_t s_tick = 0U;

void TIMER_Init(void)
{
    TIM_TimeBaseInitTypeDef tim;
    NVIC_InitTypeDef nvic;

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);

    TIM_TimeBaseStructInit(&tim);
    tim.TIM_Prescaler     = 72U - 1U;
    tim.TIM_CounterMode   = TIM_CounterMode_Up;
    tim.TIM_Period        = 1000U - 1U;
    tim.TIM_ClockDivision = TIM_CKD_DIV1;
    tim.TIM_RepetitionCounter = 0U;
    TIM_TimeBaseInit(TIM2, &tim);

    TIM_ClearFlag(TIM2, TIM_FLAG_Update);
    TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);

    nvic.NVIC_IRQChannel                   = TIM2_IRQn;
    nvic.NVIC_IRQChannelPreemptionPriority = 0x01;
    nvic.NVIC_IRQChannelSubPriority        = 0x00;
    nvic.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&nvic);

    TIM_Cmd(TIM2, ENABLE);
}

uint32_t TIMER_GetTick(void)
{
    return s_tick;
}

void TIMER_IncTick(void)
{
    s_tick++;
}
