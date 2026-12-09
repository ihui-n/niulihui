/**
 * led.c - RGB LED driver (common-anode, low level turns on).
 */
#include "led.h"

void LED_Init(void)
{
    GPIO_InitTypeDef gpio;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    gpio.GPIO_Mode  = GPIO_Mode_Out_PP;
    gpio.GPIO_Speed = GPIO_Speed_50MHz;
    gpio.GPIO_Pin   = LED_ALL_PINS;
    GPIO_Init(LED_GPIO, &gpio);

    LED_Off();
}

void LED_Off(void)
{
    /* Common anode: high level turns all channels off */
    GPIO_SetBits(LED_GPIO, LED_ALL_PINS);
}

void LED_SetColor(uint8_t color)
{
    /* Turn everything off first, then turn on only one channel */
    GPIO_SetBits(LED_GPIO, LED_ALL_PINS);

    switch (color)
    {
        case LED_COLOR_GREEN:
            GPIO_ResetBits(LED_GPIO, LED_G_PIN);
            break;
        case LED_COLOR_BLUE:
            GPIO_ResetBits(LED_GPIO, LED_B_PIN);
            break;
        case LED_COLOR_RED:
        default:
            GPIO_ResetBits(LED_GPIO, LED_R_PIN);
            break;
    }
}
