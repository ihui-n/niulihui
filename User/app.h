/**
 * app.h - Application state machine, fully interrupt driven.
 *
 *   EXTI0 (K1)   -> APP_OnKey1IRQ()  : toggle LED; on = red/green/blue cycle
 *   EXTI13 (K2)  -> APP_OnKey2IRQ()  : toggle buzzer
 *   TIM2 1ms     -> APP_OnTick()     : advance LED colour every 500 ms
 *
 * The main loop does nothing; all work happens inside interrupt handlers.
 */
#ifndef __APP_H
#define __APP_H

#include "stm32f10x.h"

#define LED_COLOR_PERIOD_MS  500U

void APP_Init(void);
void APP_OnKey1IRQ(void);
void APP_OnKey2IRQ(void);
void APP_OnTick(void);

#endif /* __APP_H */
