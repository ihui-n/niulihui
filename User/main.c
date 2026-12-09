/**
 * Board : Wildfire STM32F103ZE (Zhinan / 指南者)
 * Lib   : STM32F10x Standard Peripheral Library
 *
 * Function (no blocking delay, SysTick time base only):
 *   K1 (PA0)  : press once = LED on (colour cycles red/green/blue),
 *               press again = LED off.
 *   K2 (PC13) : press once = buzzer on, press again = buzzer off.
 *
 * Modular structure:
 *   key.c/.h     - non-blocking key scan + 20 ms debounce + press edge
 *   led.c/.h     - RGB LED driver (common anode, low level on)
 *   beep.c/.h    - buzzer driver (PA8, high level on, Wildfire Zhinan)
 *   systick.c/.h - 1 ms interrupt time base
 */

#include "stm32f10x.h"
#include "key.h"
#include "led.h"
#include "beep.h"
#include "systick.h"

/* LED colour changes every 500 ms while it is on */
#define LED_COLOR_PERIOD_MS   500U

int main(void)
{
    uint8_t  led_on     = 0U;   /* LED running flag */
    uint8_t  led_color  = LED_COLOR_RED;
    uint8_t  beep_on    = 0U;
    uint32_t color_tick = 0U;

    SysTick_Init();
    LED_Init();
    BEEP_Init();
    KEY_Init();

    while (1)
    {
        KEY_Process();

        /* ---- K1: toggle LED. While on, cycle red -> green -> blue ---- */
        if (KEY1_PressEdge() == 1U)
        {
            led_on = (uint8_t)!led_on;
            if (led_on == 1U)
            {
                led_color  = LED_COLOR_RED;
                color_tick = SysTick_GetTick();
                LED_SetColor(led_color);
            }
            else
            {
                LED_Off();
            }
        }

        if ((led_on == 1U) &&
            ((uint32_t)(SysTick_GetTick() - color_tick) >= LED_COLOR_PERIOD_MS))
        {
            color_tick = SysTick_GetTick();
            led_color++;
            if (led_color >= LED_COLOR_NUM)
            {
                led_color = LED_COLOR_RED;
            }
            LED_SetColor(led_color);
        }

        /* ---- K2: toggle buzzer ---- */
        if (KEY2_PressEdge() == 1U)
        {
            beep_on = (uint8_t)!beep_on;
            if (beep_on == 1U)
            {
                BEEP_ON();
            }
            else
            {
                BEEP_OFF();
            }
        }
    }
}

/*********************************************END OF FILE**********************/
