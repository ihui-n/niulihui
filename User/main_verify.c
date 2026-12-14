/*=============================================================================
 * USART1 Loopback Verify (STM32F103VET6 / Fire "Zhizhe" board)
 * PA9 = USART1_TX, PA10 = USART1_RX, 115200-8-N-1
 * PA8 = on-board buzzer (high level = beep, confirmed by schematic)
 *
 * How to verify:
 *   1) Open a serial terminal on the USB-SERIAL (CH340) COM port, 115200 8N1.
 *   2) On power-up you should see the banner  -> TX path is OK.
 *   3) Type any character -> it is echoed back and the buzzer beeps briefly
 *                            -> RX + TX path is OK.
 *   4) Press ENTER -> "[LOOPBACK PASS]" line is printed -> verification done.
 *===========================================================================*/
#include "stm32f10x.h"

/* BRR for 72 MHz PCLK2 / 115200 = 39.0625 -> 0x0271 */
#define USART1_BRR_115200   ((uint16_t)0x0271)

/* APB2ENR: AFIO(bit0) | GPIOA(bit2) | USART1(bit14) */
#define RCC_APB2_MASK       (0x00000001UL | 0x00000004UL | 0x00004000UL)

/* CR1: UE(13) | TE(3) | RE(2) | RXNEIE(5) */
#define USART1_CR1_MASK     (0x00002000UL | 0x00000008UL | 0x00000004UL | 0x00000020UL)

#define BEEP_ON()   (GPIOA->BSRR = (1UL << 8))
#define BEEP_OFF()  (GPIOA->BRR  = (1UL << 8))

static volatile uint8_t g_beep_ms = 0;   /* set in ISR, consumed in main loop */

/* SysTick polling delay, does not occupy the SysTick interrupt. */
static void Delay_ms(uint32_t ms)
{
    uint32_t reload = SystemCoreClock / 1000U;   /* 1 ms ticks */
    while (ms--)
    {
        SysTick->LOAD = reload - 1U;
        SysTick->VAL  = 0;
        SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_ENABLE_Msk;
        while ((SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk) == 0U) { }
    }
    SysTick->CTRL = 0;
}

static void USART1_Init(void)
{
    RCC->APB2ENR |= RCC_APB2_MASK;

    /* PA9 = AF push-pull 50MHz (0xB), PA10 = floating input (0x4) */
    GPIOA->CRH &= ~((0x0FUL << 4) | (0x0FUL << 8));
    GPIOA->CRH |=  ((0x0BUL << 4) | (0x04UL << 8));

    USART1->BRR = USART1_BRR_115200;
    USART1->CR1 = USART1_CR1_MASK;

    /* NVIC: USART1_IRQn = 37 -> ISER[1], bit 5 */
    NVIC->ISER[1] = (1UL << 5);
}

static void BEEP_GPIO_Init(void)
{
    /* PA8 push-pull output 50MHz, default OFF */
    GPIOA->CRH &= ~(0x0FUL << 0);
    GPIOA->CRH |=  (0x03UL << 0);
    BEEP_OFF();
}

static void USART1_SendByte(uint8_t byte)
{
    while ((USART1->SR & USART_SR_TXE) == 0U) { }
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

void USART1_IRQHandler(void)
{
    uint8_t data;

    if ((USART1->SR & USART_SR_RXNE) != 0U)
    {
        data = (uint8_t)USART1->DR;      /* read clears RXNE */
        USART1_SendByte(data);           /* echo back */

        g_beep_ms = 40U;                 /* brief audible feedback */

        if (data == '\r' || data == '\n')
        {
            USART1_SendStr("\r\n[LOOPBACK PASS] USART1 TX/RX OK!\r\n");
        }
    }
}

int main(void)
{
    USART1_Init();
    BEEP_GPIO_Init();

    USART1_SendStr("\r\n=== USART1 LOOPBACK VERIFY ===\r\n");
    USART1_SendStr("Baud 115200 8N1 | PA9(TX) PA10(RX)\r\n");
    USART1_SendStr("Type any char to echo+beep, press ENTER for PASS.\r\n");

    /* power-on beep so the board is visibly alive */
    g_beep_ms = 120U;

    while (1)
    {
        if (g_beep_ms != 0U)
        {
            BEEP_ON();
            Delay_ms(g_beep_ms);
            BEEP_OFF();
            g_beep_ms = 0U;
        }
    }
}
