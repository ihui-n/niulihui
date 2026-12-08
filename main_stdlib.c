/**
 * 野火 STM32F103 指南者开发板 —— 蜂鸣器“两短一长”循环鸣响
 * Keil5 工程可直接替换 main.c 使用（标准固件库版本）
 *
 * 板载蜂鸣器：PA8，有源蜂鸣器，PA8 置高电平鸣响，置低电平停止
 *
 * 鸣响节奏：短鸣(200ms) → 停(150ms) → 短鸣(200ms) → 停(300ms)
 *           → 长鸣(600ms) → 停(1000ms) → 循环
 */

#include "stm32f10x.h"

/* ============ 蜂鸣器引脚定义（如换板子在此处改） ============ */
#define BEEP_PORT        GPIOA
#define BEEP_PIN         GPIO_Pin_8
#define BEEP_RCC_APB2    RCC_APB2Periph_GPIOA
#define BEEP_ON()        GPIO_SetBits(BEEP_PORT, BEEP_PIN)   /* 高电平响 */
#define BEEP_OFF()       GPIO_ResetBits(BEEP_PORT, BEEP_PIN)  /* 低电平停 */

/* 各段时长（单位 ms，可自行调整） */
#define SHORT_TIME   200U    /* 短鸣时长 */
#define GAP_SHORT    150U   /* 两声短鸣之间的停顿 */
#define LONG_TIME    600U    /* 长鸣时长 */
#define GAP_LONG     1000U   /* 一轮结束后的停顿 */

/* 简易毫秒延时（72MHz 主频，粗略延时，蜂鸣器节奏足够用） */
static void Delay_ms(uint32_t ms)
{
    uint32_t i, j;
    for (i = 0; i < ms; i++)
        for (j = 0; j < 8000; j++)
            ;
}

/* 蜂鸣器 GPIO 初始化：推挽输出 */
static void BEEP_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(BEEP_RCC_APB2, ENABLE);

    GPIO_InitStructure.GPIO_Pin   = BEEP_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;   /* 推挽输出 */
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(BEEP_PORT, &GPIO_InitStructure);

    BEEP_OFF();   /* 上电默认静音 */
}

int main(void)
{
    BEEP_GPIO_Init();

    while (1)
    {
        /* 第一声短鸣 */
        BEEP_ON();
        Delay_ms(SHORT_TIME);
        BEEP_OFF();
        Delay_ms(GAP_SHORT);

        /* 第二声短鸣 */
        BEEP_ON();
        Delay_ms(SHORT_TIME);
        BEEP_OFF();
        Delay_ms(GAP_SHORT);

        /* 长鸣 */
        BEEP_ON();
        Delay_ms(LONG_TIME);
        BEEP_OFF();
        Delay_ms(GAP_LONG);
    }
}
//（注：内容由AI生成）
