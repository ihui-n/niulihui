/**
 * app.c - Fully interrupt driven application.
 *
 * K1 EXTI  -> toggle LED; while on, colour cycles red -> green -> blue
 * K2 EXTI  -> toggle buzzer
 * TIM2 tick -> drive the 500 ms colour rotation
 */
#include "app.h"
#include "led.h"
#include "beep.h"
#include "timer.h"

static uint8_t s_led_on    = 0U;
static uint8_t s_color     = LED_COLOR_RED;
static uint8_t s_beep_on   = 0U;
static uint32_t s_color_tick = 0U;

void APP_Init(void)
{
    s_led_on     = 0U;
    s_color      = LED_COLOR_RED;
    s_beep_on    = 0U;
    s_color_tick = 0U;

    LED_Init();
    BEEP_Init();
}

/* Called from EXTI0_IRQHandler after de-bounce confirms a K1 press */
void APP_OnKey1IRQ(void)
{
    s_led_on = (uint8_t)!s_led_on;

    if (s_led_on == 1U)
    {
        s_color      = LED_COLOR_RED;
        s_color_tick = TIMER_GetTick();
        LED_SetColor(s_color);
    }
    else
    {
        LED_Off();
    }
}

/* Called from EXTI15_10_IRQHandler after de-bounce confirms a K2 press */
void APP_OnKey2IRQ(void)
{
    s_beep_on = (uint8_t)!s_beep_on;

    if (s_beep_on == 1U)
    {
        BEEP_ON();
    }
    else
    {
        BEEP_OFF();
    }
}

/* Called from TIM2_IRQHandler every 1 ms */
void APP_OnTick(void)
{
    if ((s_led_on == 1U) &&
        ((uint32_t)(TIMER_GetTick() - s_color_tick) >= LED_COLOR_PERIOD_MS))
    {
        s_color_tick = TIMER_GetTick();
        s_color++;
        if (s_color >= LED_COLOR_NUM)
        {
            s_color = LED_COLOR_RED;
        }
        LED_SetColor(s_color);
    }
}
