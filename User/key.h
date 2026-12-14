/**
 * key.h - Key driver based on EXTI external interrupts (Wildfire Zhinan).
 *
 *   K1 -> PA0  -> EXTI_Line0   (pressed = high level, rising edge)
 *   K2 -> PC13 -> EXTI_Line13  (pressed = high level, rising edge)
 *
 * De-bouncing is non-blocking: the ISR timestamps each edge using the
 * TIMER millisecond tick and ignores further edges within KEY_DEBOUNCE_MS.
 */
#ifndef __KEY_H
#define __KEY_H

#include "stm32f10x.h"

#define K1_GPIO          GPIOA
#define K1_PIN           GPIO_Pin_0
#define K1_GPIO_SRC      GPIO_PortSourceGPIOA
#define K1_PIN_SRC       GPIO_PinSource0
#define K1_EXTI_LINE     EXTI_Line0
#define K1_EXTI_IRQn     EXTI0_IRQn

#define K2_GPIO          GPIOC
#define K2_PIN           GPIO_Pin_13
#define K2_GPIO_SRC      GPIO_PortSourceGPIOC
#define K2_PIN_SRC       GPIO_PinSource13
#define K2_EXTI_LINE     EXTI_Line13
#define K2_EXTI_IRQn     EXTI15_10_IRQn

#define KEY_DEBOUNCE_MS  20U

void    KEY_Init(void);
uint8_t KEY1_PressedIRQ(void);  /* call inside EXTI0_IRQHandler */
uint8_t KEY2_PressedIRQ(void);  /* call inside EXTI15_10_IRQHandler */

#endif /* __KEY_H */
