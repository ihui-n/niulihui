/**
 * beep.h - Buzzer driver for Wildfire F103 Zhinan (指南者)
 *
 *   BEEP -> PA8, high level turns the buzzer on.
 *   (PA8 -> R18 1K -> Q1 S8050 -> BEEP1, active-high)
 */
#ifndef __BEEP_H
#define __BEEP_H

#include "stm32f10x.h"

#define BEEP_GPIO        GPIOA
#define BEEP_PIN         GPIO_Pin_8
#define BEEP_RCC         RCC_APB2Periph_GPIOA

void BEEP_Init(void);
void BEEP_ON(void);
void BEEP_OFF(void);

#endif /* __BEEP_H */
