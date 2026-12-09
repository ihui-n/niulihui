/**
 * beep.c - Buzzer driver (PA8, high level = on) for Wildfire Zhinan.
 */
#include "beep.h"

void BEEP_Init(void)
{
    GPIO_InitTypeDef gpio;

    RCC_APB2PeriphClockCmd(BEEP_RCC, ENABLE);

    gpio.GPIO_Mode  = GPIO_Mode_Out_PP;
    gpio.GPIO_Speed = GPIO_Speed_50MHz;
    gpio.GPIO_Pin   = BEEP_PIN;
    GPIO_Init(BEEP_GPIO, &gpio);

    BEEP_OFF();
}

void BEEP_ON(void)
{
    GPIO_SetBits(BEEP_GPIO, BEEP_PIN);
}

void BEEP_OFF(void)
{
    GPIO_ResetBits(BEEP_GPIO, BEEP_PIN);
}
