#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f1xx_hal.h"
#include "task_config.h"

/* 引脚（野火指南者原理图）：
 * LED  R=PB5 G=PB0 B=PB1 (共阳, 低亮)
 * BEEP PA8 (S8550 PNP, 低鸣)
 * KEY1 PA0(按下高) KEY2 PC13(按下低)
 * USART1 TX=PA9 RX=PA10 115200
 * DHT11 DATA=PE6 (3.3V) */
#define LED_R_PORT  GPIOB
#define LED_R_PIN   GPIO_PIN_5
#define LED_G_PORT  GPIOB
#define LED_G_PIN   GPIO_PIN_0
#define LED_B_PORT  GPIOB
#define LED_B_PIN   GPIO_PIN_1
#define LED_CLK()   __HAL_RCC_GPIOB_CLK_ENABLE()
#define LED_ON      GPIO_PIN_RESET
#define LED_OFF     GPIO_PIN_SET

#define BEEP_PORT   GPIOA
#define BEEP_PIN    GPIO_PIN_8
#define BEEP_CLK()  __HAL_RCC_GPIOA_CLK_ENABLE()
#define BEEP_ON_LVL  GPIO_PIN_RESET
#define BEEP_OFF_LVL GPIO_PIN_SET

#define KEY1_PORT   GPIOA
#define KEY1_PIN    GPIO_PIN_0
#define KEY1_CLK()  __HAL_RCC_GPIOA_CLK_ENABLE()
#define KEY1_DOWN() (HAL_GPIO_ReadPin(KEY1_PORT, KEY1_PIN) == GPIO_PIN_SET)
#define KEY2_PORT   GPIOC
#define KEY2_PIN    GPIO_PIN_13
#define KEY2_CLK()  __HAL_RCC_GPIOC_CLK_ENABLE()
#define KEY2_DOWN() (HAL_GPIO_ReadPin(KEY2_PORT, KEY2_PIN) == GPIO_PIN_RESET)

#define DHT_PORT    GPIOE
#define DHT_PIN     GPIO_PIN_6
#define DHT_CLK()   __HAL_RCC_GPIOE_CLK_ENABLE()

#define UART_SYNC   USART1
#define UART_CLK()  __HAL_RCC_USART1_CLK_ENABLE()
#define UART_GPIO_CLK() __HAL_RCC_GPIOA_CLK_ENABLE()
#define UART_TX_PORT GPIOA
#define UART_TX_PIN  GPIO_PIN_9
#define UART_RX_PORT GPIOA
#define UART_RX_PIN  GPIO_PIN_10
#define UART_BAUD    115200

void Error_Handler(void);
void SystemClock_Config(void);

#ifdef __cplusplus
}
#endif
#endif /* __MAIN_H */
