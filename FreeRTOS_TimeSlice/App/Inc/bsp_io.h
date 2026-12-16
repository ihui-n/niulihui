#ifndef __BSP_IO_H
#define __BSP_IO_H

#include "main.h"

void LED_Init(void);
void LED_Set(LedColor_t c, GPIO_PinState st);
void LED_AllOff(void);

void BEEP_Init(void);
void BEEP_Set(GPIO_PinState st);

void KEY_Init(void);
void USART1_Init(void);
void USART1_SendStr(const char *s);

extern UART_HandleTypeDef huart1;
extern uint8_t g_rxByte;

#endif /* __BSP_IO_H */
