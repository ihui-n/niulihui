#ifndef __USART_H
#define __USART_H
#include "stm32f10x.h"
#include <stdio.h>

#define USART1_BAUD 115200

void USART1_Init(uint32_t baud);
void USART1_SendByte(uint8_t ch);
void USART1_SendString(const char *str);

#endif
