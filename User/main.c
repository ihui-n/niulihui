/**
 * Board : Wildfire STM32F103ZE (Zhinan / 指南者)
 * Lib   : STM32F10x Standard Peripheral Library
 *
 * Fully interrupt + hardware-timer driven (no blocking delay, no polling):
 *   K1 (PA0,  EXTI0)   : press once = LED on, red/green/blue cycle,
 *                        press again = LED off.
 *   K2 (PC13, EXTI13)  : press once = buzzer on, press again = buzzer off.
 *   TIM2 1 ms update   : time base for key de-bounce and 500 ms colour rotation.
 *
 * The main loop is empty; every action is triggered inside an ISR.
 *
 * Modular structure:
 *   key.c/.h     - EXTI0 / EXTI13 external interrupts + 20 ms de-bounce
 *   timer.c/.h   - TIM2 1 ms hardware timer time base
 *   app.c/.h     - interrupt-driven application state machine
 *   led.c/.h     - RGB LED driver (common anode, low level on)
 *   beep.c/.h    - buzzer driver (PA8, high level on)
 */
#include "stm32f10x.h"
#include "timer.h"
#include "key.h"
#include "app.h"

int main(void)
{
    TIMER_Init();   /* TIM2: 1 ms hardware timer, must be ready before EXTI de-bounce */
    APP_Init();     /* LED + buzzer GPIO init */
    KEY_Init();     /* EXTI0 / EXTI13 rising-edge interrupts */

    /* Nothing to do here - all work is performed in the interrupt handlers. */
    while (1)
    {
    }
}

/*********************************************END OF FILE**********************/
