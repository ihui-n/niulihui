/**
 * @brief  系统时钟初始化：外部 8MHz 晶振 -> PLL 9 倍频 -> 72MHz
 *         指南者 STM32F103VET6 适用，使用纯寄存器配置，不依赖标准外设库
 */
#include "stm32f10x.h"

uint32_t SystemCoreClock = 72000000;

void SystemInit(void)
{
    uint32_t tmp = 0;

    /* 复位 RCC 到默认状态 */
    RCC->CR |= (uint32_t)0x00000001;                 /* 打开内部 HSI */
    RCC->CFGR &= (uint32_t)0xF8FF0000;
    RCC->CR &= (uint32_t)0xFEF6FFFF;                 /* 关 HSE/PLL/CSS */
    RCC->CR &= (uint32_t)0xFFFBFFFF;                 /* HSE 不旁路 */
    RCC->CFGR &= (uint32_t)0xFF80FFFF;               /* 清 PLL 配置 */
    RCC->CR &= (uint32_t)0xEBFFFFFF;                 /* 关 PLL2/PLL3 */
    RCC->CIR = 0x00FF0000;                           /* 清中断标志 */

    /* 打开 HSE 并等待稳定 */
    RCC->CR |= (uint32_t)(1 << 16);
    while ((RCC->CR & (uint32_t)(1 << 17)) == 0) {}

    /* FLASH 等待周期：72MHz 需要 2 个等待周期 */
    FLASH->ACR &= (uint32_t)(~0x07);
    FLASH->ACR |= (uint32_t)0x02;

    /* PLL 时钟源 = HSE，不分频，9 倍频 -> 72MHz */
    RCC->CFGR &= (uint32_t)~((3 << 16) | (1 << 17) | (0x0F << 18));
    RCC->CFGR |= (uint32_t)((1 << 16) | (0x07 << 18));

    /* AHB = 72MHz, APB1 = 36MHz, APB2 = 72MHz, ADC = 12MHz */
    RCC->CFGR &= (uint32_t)~((0x0F << 4) | (0x07 << 8) | (0x07 << 11) | (0x03 << 14));
    RCC->CFGR |= (uint32_t)((0x04 << 8) | (0x02 << 14));

    /* 打开 PLL 并等待锁定 */
    RCC->CR |= (uint32_t)(1 << 24);
    while ((RCC->CR & (uint32_t)(1 << 25)) == 0) {}

    /* 系统时钟切换到 PLL */
    RCC->CFGR &= (uint32_t)(~(0x03 << 0));
    RCC->CFGR |= (uint32_t)(0x02 << 0);
    while ((RCC->CFGR & (uint32_t)(0x03 << 2)) != (uint32_t)(0x02 << 2)) {}

    tmp = RCC->CFGR;
    (void)tmp;
    SystemCoreClock = 72000000;
}

void SystemCoreClockUpdate(void)
{
    SystemCoreClock = 72000000;
}
