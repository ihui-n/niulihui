/** @brief USART1(PA9-TX / PA10-RX) 初始化 + printf 重定向，接板载 CH340 USB 转串口 */
#include "usart.h"
#include "stm32f10x.h"

#pragma import(__use_no_semihosting)

struct __FILE { int handle; };
FILE __stdout;

void _sys_exit(int x) { x = x; }
void _ttywrch(int ch) { (void)ch; }

int fputc(int ch, FILE *f)
{
    (void)f;
    while ((USART1->SR & (1 << 7)) == 0) {}     /* 等待发送寄存器空 */
    USART1->DR = (uint8_t)ch;
    return ch;
}

void USART1_Init(uint32_t baud)
{
    /* 使能 GPIOA、USART1、AFIO 时钟 */
    RCC->APB2ENR |= (1 << 2) | (1 << 14) | (1 << 0);

    /* PA9 = TX 复用推挽 50MHz; PA10 = RX 浮空输入 */
    GPIOA->CRL &= 0xFFFF00FF;
    GPIOA->CRL |= 0x00004B00;

    USART1->BRR = (72000000 + baud / 2) / baud;  /* 16 倍过采样 */
    USART1->CR1 = (1 << 13) | (1 << 3) | (1 << 2); /* UE + TE + RE */
    USART1->CR2 = 0;
    USART1->CR3 = 0;
}

void USART1_SendByte(uint8_t ch)
{
    while ((USART1->SR & (1 << 7)) == 0) {}
    USART1->DR = ch;
}

void USART1_SendString(const char *str)
{
    while (*str) {
        USART1_SendByte((uint8_t)*str++);
    }
}
