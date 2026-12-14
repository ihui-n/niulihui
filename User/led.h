/**
 * led.h - RGB LED driver for Wildfire F103 Zhinan (指南者)
 *
 *   Common-anode RGB LED -> PB5(red) / PB0(green) / PB1(blue).
 *   Low level turns a channel on. K1 toggles the LED; while it is on,
 *   the colour cycles red -> green -> blue.
 */
#ifndef __LED_H
#define __LED_H

#include "stm32f10x.h"

#define LED_GPIO         GPIOB
#define LED_R_PIN        GPIO_Pin_5   /* red   */
#define LED_G_PIN        GPIO_Pin_0   /* green */
#define LED_B_PIN        GPIO_Pin_1   /* blue  */
#define LED_ALL_PINS     (LED_R_PIN | LED_G_PIN | LED_B_PIN)

/* Colour indices used by LED_SetColor() */
#define LED_COLOR_RED     0U
#define LED_COLOR_GREEN   1U
#define LED_COLOR_BLUE    2U
#define LED_COLOR_NUM     3U

void LED_Init(void);
void LED_Off(void);                 /* turn all channels off */
void LED_SetColor(uint8_t color);   /* colour index: 0 red, 1 green, 2 blue */

#endif /* __LED_H */
