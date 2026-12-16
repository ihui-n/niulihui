/* DHT11 驱动: DATA=PE6, VCC=3.3V, 单总线, 校验和校验 */
#include "bsp_dht11.h"
#include <stddef.h>

static uint32_t cycPerUs;

static void delay_us(uint32_t us)
{
    uint32_t start = DWT->CYCCNT;
    uint32_t n = us * cycPerUs;
    while ((DWT->CYCCNT - start) < n) { __NOP(); }
}

static void dq_out(uint8_t level)
{
    GPIO_InitTypeDef g;
    g.Pin = DHT_PIN;
    g.Mode = GPIO_MODE_OUTPUT_PP;
    g.Pull = GPIO_NOPULL;
    g.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(DHT_PORT, &g);
    HAL_GPIO_WritePin(DHT_PORT, DHT_PIN, level ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

static void dq_in(void)
{
    GPIO_InitTypeDef g;
    g.Pin = DHT_PIN;
    g.Mode = GPIO_MODE_INPUT;
    g.Pull = GPIO_NOPULL;
    g.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(DHT_PORT, &g);
}

static uint8_t dq_read(void)
{
    return HAL_GPIO_ReadPin(DHT_PORT, DHT_PIN) == GPIO_PIN_SET ? 1U : 0U;
}

void DHT11_Init(void)
{
    DHT_CLK();
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CYCCNT = 0;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
    cycPerUs = SystemCoreClock / 1000000U;
    dq_out(1);
}

/* 返回 0=成功 1=空指针 2=无响应 3=校验失败 */
uint8_t DHT11_Read(DhtData_t *out)
{
    uint8_t buf[5] = {0};
    uint8_t i, j;
    uint16_t t;

    if (out == NULL) return 1;

    dq_out(0);
    delay_us(18000);
    dq_out(1);
    delay_us(30);
    dq_in();

    taskENTER_CRITICAL();
    t = 0; while (dq_read() == 1U) { if (++t > 200) { taskEXIT_CRITICAL(); return 2; } delay_us(1); }
    t = 0; while (dq_read() == 0U) { if (++t > 200) { taskEXIT_CRITICAL(); return 2; } delay_us(1); }
    t = 0; while (dq_read() == 1U) { if (++t > 200) { taskEXIT_CRITICAL(); return 2; } delay_us(1); }

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 8; j++) {
            t = 0; while (dq_read() == 0U) { if (++t > 200) { taskEXIT_CRITICAL(); return 2; } delay_us(1); }
            delay_us(40);
            if (dq_read() == 1U) buf[i] |= (uint8_t)(1U << (7U - j));
            t = 0; while (dq_read() == 1U) { if (++t > 200) break; delay_us(1); }
        }
    }
    taskEXIT_CRITICAL();

    if ((uint8_t)(buf[0] + buf[1] + buf[2] + buf[3]) != buf[4]) return 3;

    out->humiInt = buf[0];
    out->humiDec = buf[1];
    out->tempInt = buf[2];
    out->tempDec = buf[3];
    out->valid   = 1;
    return 0;
}
