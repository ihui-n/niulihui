/**
 * key.h - Key driver (K1 / K2) for Wildfire F103 Badao V2
 *
 *   K1 -> PA0, pressed = high level
 *   K2 -> PC13, pressed = high level
 *   Non-blocking 20 ms debounce based on the SysTick millisecond time base.
 */
#ifndef __KEY_H
#define __KEY_H

#include "stm32f10x.h"

#define K1_GPIO          GPIOA
#define K1_PIN           GPIO_Pin_0
#define K2_GPIO          GPIOC
#define K2_PIN           GPIO_Pin_13

#define K1_IS_PRESSED()  (GPIO_ReadInputDataBit(K1_GPIO, K1_PIN) == Bit_SET)
#define K2_IS_PRESSED()  (GPIO_ReadInputDataBit(K2_GPIO, K2_PIN) == Bit_SET)

#define KEY_DEBOUNCE_MS  20U

void    KEY_Init(void);
void    KEY_Process(void);       /* Call once per loop, refresh debounce/edges */
uint8_t KEY1_PressEdge(void);    /* 1 = K1 was just pressed (edge), consumes it */
uint8_t KEY2_PressEdge(void);    /* 1 = K2 was just pressed (edge), consumes it */
uint8_t KEY1_IsDown(void);
uint8_t KEY2_IsDown(void);

#endif /* __KEY_H */
