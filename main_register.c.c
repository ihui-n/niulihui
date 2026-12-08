/**
 * 蜂鸣器“两短一长”循环鸣响 —— 寄存器版本（不依赖标准库，最小工程可直接用）
 * 目标：野火 STM32F103 指南者，蜂鸣器 PA8，高电平鸣响
 *
 * 若使用其他野火板子，对照下表修改 BEEP_PORT / BEEP_PIN：
 *   指南者 F103ZET6 : PA8  (高电平响)
 *   霸道   F103ZET6 : PC0  (高电平响)
 *   MINI   F103RCT6 : PC1  (高电平响)
 */

#include "stm32f10x.h"

/* ============ 蜂鸣器引脚定义 ============ */
#define BEEP_PORT        GPIOA
#define BEEP_PIN          8U

#define SHORT_TIME   200U
#define GAP_SHORT    150U
#define LONG_TIME    600U
#define GAP_LONG     1000U

static void Delay_ms(uint32_t ms)
{
    uint32_t i, j;
    for (i = 0; i < ms; i++)
        for (j = 0; j < 8000; j++)
            ;
}

static void BEEP_GPIO_Init(void)
{
    /* 开启 GPIOA 时钟（APB2 第 2 位） */
    RCC->APB2ENR |= (1U << 2);

    /* PA8 属于 CRH，配置为通用推挽输出、50MHz：
       CRH 中 PB8 对应位 [19:16]，输出模式 0011 */
    BEEP_PORT->CRH &= ~(0x0FU << (4U * (BEEP_PIN - 8U)));
    BEEP_PORT->CRH |=  (0x03U << (4U * (BEEP_PIN - 8U)));

    /* 默认静音 */
    BEEP_PORT->BRR = (1U << BEEP_PIN);
}

int main(void)
{
    BEEP_GPIO_Init();

    while (1)
    {
        /* 第一短声 */
        BEEP_PORT->BSRR = (1U << BEEP_PIN);
        Delay_ms(SHORT_TIME);
        BEEP_PORT->BRR  = (1U << BEEP_PIN);
        Delay_ms(GAP_SHORT);

        /* 第二短声 */
        BEEP_PORT->BSRR = (1U << BEEP_PIN);
        Delay_ms(SHORT_TIME);
        BEEP_PORT->BRR  = (1U << BEEP_PIN);
        Delay_ms(GAP_SHORT);

        /* 长声 */
        BEEP_PORT->BSRR = (1U << BEEP_PIN);
        Delay_ms(LONG_TIME);
        BEEP_PORT->BRR  = (1U << BEEP_PIN);
        Delay_ms(GAP_LONG);
    }
}
//（注：内容由AI生成）
