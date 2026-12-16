/**
 * @brief DHT11 单总线驱动 —— 数据线 PE6（野火指南者板载 DHT11 接口）
 *        纯寄存器实现，起始信号 -> 响应 -> 40bit 数据 -> 校验
 */
#include "dht11.h"
#include "delay.h"

#define DHT11_CRL_SHIFT  24            /* PE6 对应 CRL 的 [27:24] */
#define DHT11_CR_MASK    (0xF << DHT11_CRL_SHIFT)
#define DHT11_MODE_OUT   (0x3 << DHT11_CRL_SHIFT)   /* 推挽输出 50MHz */
#define DHT11_MODE_IN    (0x4 << DHT11_CRL_SHIFT)   /* 浮空输入 */

static void DHT11_Mode_Out(void)
{
    GPIOE->CRL &= ~DHT11_CR_MASK;
    GPIOE->CRL |= DHT11_MODE_OUT;
}

static void DHT11_Mode_In(void)
{
    GPIOE->CRL &= ~DHT11_CR_MASK;
    GPIOE->CRL |= DHT11_MODE_IN;
}

#define DHT11_HIGH()   (GPIOE->BSRR = DHT11_GPIO_PIN)
#define DHT11_LOW()    (GPIOE->BRR  = DHT11_GPIO_PIN)
#define DHT11_READ()   ((GPIOE->IDR & DHT11_GPIO_PIN) ? 1 : 0)

void DHT11_Init(void)
{
    RCC->APB2ENR |= DHT11_GPIO_CLK;
    DHT11_Mode_Out();
    DHT11_HIGH();
    delay_ms(1000);                  /* 上电稳定 1s */
}

/* 等待总线变为指定电平，返回 0 表示超时 */
static uint8_t DHT11_WaitLevel(uint8_t level, uint32_t timeout_us)
{
    while (DHT11_READ() != level) {
        delay_us(1);
        if (--timeout_us == 0) return 0;
    }
    return 1;
}

static uint8_t DHT11_ReadByte(void)
{
    uint8_t i, bit = 0, byte = 0;

    for (i = 0; i < 8; i++) {
        /* 每位以约 50us 低电平开始 */
        if (!DHT11_WaitLevel(0, 100)) return 0;
        /* 26~28us 高电平 = 0，70us 高电平 = 1 */
        delay_us(40);
        bit = DHT11_READ() ? 1 : 0;
        if (bit) {
            /* 等待该位高电平结束 */
            if (!DHT11_WaitLevel(0, 100)) return 0;
        }
        byte <<= 1;
        byte |= bit;
    }
    return byte;
}

uint8_t DHT11_Read_TempAndHumidity(DHT11_Data_TypeDef *data)
{
    uint8_t buf[5];
    uint8_t i;

    /* 主机发送起始信号：拉低 >=18ms，再拉高 20~40us */
    DHT11_Mode_Out();
    DHT11_LOW();
    delay_ms(20);
    DHT11_HIGH();
    delay_us(30);

    /* 切换为输入，等待 DHT11 响应 */
    DHT11_Mode_In();

    /* DHT11 响应：80us 低电平 + 80us 高电平 */
    if (!DHT11_WaitLevel(0, 100)) return 1;
    if (!DHT11_WaitLevel(1, 100)) return 1;

    for (i = 0; i < 5; i++) {
        buf[i] = DHT11_ReadByte();
    }

    /* 读完后总线释放，恢复高电平 */
    DHT11_Mode_Out();
    DHT11_HIGH();

    /* 校验和 = 湿度整数 + 湿度小数 + 温度整数 + 温度小数 */
    if ((uint8_t)(buf[0] + buf[1] + buf[2] + buf[3]) != buf[4]) {
        return 2;                    /* 校验失败 */
    }

    data->humi_int  = buf[0];
    data->humi_deci = buf[1];
    data->temp_int  = buf[2];
    data->temp_deci = buf[3];
    data->check_sum = buf[4];
    return 0;                        /* 成功 */
}
