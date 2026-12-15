/*=============================================================================
 * USART1 Echo (STM32F103VET6 / Fire "Zhizhe" board)
 * PA9 = USART1_TX, PA10 = USART1_RX, 115200-8-N-1
 * Register-level implementation: only needs stm32f10x.h
 *===========================================================================*/
#include "stm32f10x.h"

/* BRR for 72 MHz PCLK2 / 115200 = 39.0625 -> 0x0271 */
#define USART1_BRR_115200   ((uint16_t)0x0271)

/* APB2ENR: AFIO(bit0) | GPIOA(bit2) | USART1(bit14) */
#define RCC_APB2_MASK       (0x00000001UL | 0x00000004UL | 0x00004000UL)

/* CR1: UE(13) | TE(3) | RE(2) | RXNEIE(5) */
#define USART1_CR1_MASK     (0x00002000UL | 0x00000008UL | 0x00000004UL | 0x00000020UL)

static void USART1_Init(void)
{
    /* 1. clocks */
    RCC->APB2ENR |= RCC_APB2_MASK;

    /* 2. GPIO: PA9 = alternate-function push-pull 50MHz (CNF=10,MODE=11 -> 0xB)
     *         PA10 = floating input (CNF=01,MODE=00 -> 0x4)
     *    CRH: pin p (8..15) uses bits [(p-8)*4 + 3 : (p-8)*4] */
    GPIOA->CRH &= ~((0x0FUL << 4) | (0x0FUL << 8));
    GPIOA->CRH |=  ((0x0BUL << 4) | (0x04UL << 8));

    /* 3. baud rate */
    USART1->BRR = USART1_BRR_115200;

    /* 4. enable USART, TX, RX and RX-not-empty interrupt */
    USART1->CR1 = USART1_CR1_MASK;

    /* 5. NVIC: USART1_IRQn = 37 -> ISER[1], bit 5 */
    NVIC->ISER[1] = (1UL << 5);
}

static void USART1_SendByte(uint8_t byte)
{
    while ((USART1->SR & USART_SR_TXE) == 0) { }
    USART1->DR = byte;
}

static void USART1_SendStr(const char *str)
{
    while (*str != '\0')
    {
        USART1_SendByte((uint8_t)*str);
        str++;
    }
}

/* Interrupt handler: echo every received byte back unchanged. */
void USART1_IRQHandler(void)
{
    uint8_t data;

    if ((USART1->SR & USART_SR_RXNE) != 0)
    {
        data = (uint8_t)USART1->DR;   /* read clears RXNE */
        USART1->DR = data;            /* transmit the same byte */
    }
}

int main(void)
{
    USART1_Init();
    USART1_SendStr("\r\n[USART1 ECHO READY] 115200-8-N-1\r\n");

    while (1)
    {
        /* all work is done in the USART1 receive interrupt */
    }
}
