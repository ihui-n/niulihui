#ifndef __DHT11_H
#define __DHT11_H
#include "stm32f10x.h"

/* 指南者原理图：板载 DHT11/DS18B20 接口的数据线接在 PE6 */
#define DHT11_GPIO_PORT   GPIOE
#define DHT11_GPIO_CLK    (1 << 6)      /* RCC_APB2ENR 中 GPIOEEN */
#define DHT11_GPIO_PIN    (1 << 6)      /* PE6 */

typedef struct
{
    uint8_t humi_int;     /* 湿度整数 */
    uint8_t humi_deci;    /* 湿度小数 */
    uint8_t temp_int;     /* 温度整数 */
    uint8_t temp_deci;    /* 温度小数 */
    uint8_t check_sum;    /* 校验和 */
} DHT11_Data_TypeDef;

void    DHT11_Init(void);
uint8_t DHT11_Read_TempAndHumidity(DHT11_Data_TypeDef *data);

#endif
