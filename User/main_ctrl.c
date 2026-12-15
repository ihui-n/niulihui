/*=============================================================================
 * USART1 Command Control - Wildfire "Zhinan" STM32F103VET6
 * -----------------------------------------------------------------------------
 * Hardware (confirmed from schematic & existing board drivers):
 *   USART1 : PA9 = TX, PA10 = RX, 115200-8-N-1
 *   Buzzer : PA8, active HIGH (PA8 -> R -> S8050 -> BEEP)
 *   RGB LED: common anode, PB5=red / PB0=green / PB1=blue, LOW level = ON
 *
 * Commands (type in serial terminal and click manual send):
 *   '1' -> buzzer ON
 *   '2' -> buzzer OFF
 *   '3' -> LED ON  (red channel)
 *   '4' -> LED OFF
 *   any other character is echoed back unchanged
 *===========================================================================*/
#include "stm32f10x.h"

/* BRR for 72 MHz PCLK2 / 115200 = 39.0625 -> 0x0271 */
#define USART1_BRR_115200  ((uint16_t)0x0271)

/* APB2ENR: AFIO(bit0) | GPIOA(bit2) | GPIOB(bit3) | USART1(bit14) */
#define RCC_APB2_MASK      (0x00000001UL | 0x00000004UL | 0x00000008UL | 0x00004000UL)

/* CR1: UE(13) | TE(3) | RE(2) | RXNEIE(5) */
#define USART1_CR1_MASK    (0x00002000UL | 0x00000008UL | 0x00000004UL | 0x00000020UL)

/* Buzzer on PA8: high level = ON */
#define BEEP_ON()          (GPIOA->BSRR = (1UL << 8))
#define BEEP_OFF()         (GPIOA->BRR  = (1UL << 8))

/* Red LED on PB5, common anode: low level = ON */
#define LED_ON()           (GPIOB->BRR  = (1UL << 5))
#define LED_OFF()          (GPIOB->BSRR = (1UL << 5))

static void Output_GPIO_Init(void)
{
    /* PA8: buzzer, general push-pull 50MHz -> CRH[3:0] = 0x3 */
    GPIOA->CRH &= ~(0x0FUL << 0);
    GPIOA->CRH |=  (0x03UL << 0);
    BEEP_OFF();

    /* PB0/PB1/PB5: RGB LED channels, push-pull 50MHz, all OFF at power-on.
     * CRL: PB0 -> bits[3:0], PB1 -> bits[7:4], PB5 -> bits[23:20] */
    GPIOB->CRL &= ~((0x0FUL << 0) | (0x0FUL << 4) | (0x0FUL << 20));
    GPIOB->CRL |=  ((0x03UL << 0) | (0x03UL << 4) | (0x03UL << 20));
    GPIOB->BSRR = (1UL << 0) | (1UL << 1) | (1UL << 5);   /* high = all LEDs off */
}

static void USART1_Init(void)
{
    /* 1. clocks (AFIO, GPIOA, GPIOB, USART1) */
    RCC->APB2ENR |= RCC_APB2_MASK;

    /* 2. output pins: buzzer + LED */
    Output_GPIO_Init();

    /* 3. PA9 = AF push-pull 50MHz (0xB), PA10 = floating input (0x4) */
    GPIOA->CRH &= ~((0x0FUL << 4) | (0x0FUL << 8));
    GPIOA->CRH |=  ((0x0BUL << 4) | (0x04UL << 8));

    /* 4. baud rate 115200 */
    USART1->BRR = USART1_BRR_115200;

    /* 5. enable USART / TX / RX / RXNE interrupt */
    USART1->CR1 = USART1_CR1_MASK;

    /* 6. NVIC: USART1_IRQn = 37 -> ISER[1], bit 5 */
    NVIC->ISER[1] = (1UL << 5);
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

/* UART receive interrupt: echo the character, then execute commands 1/2/3/4. */
void USART1_IRQHandler(void)
{
    uint8_t data;

    if ((USART1->SR & USART_SR_RXNE) != 0U)
    {
        data = (uint8_t)USART1->DR;      /* read clears RXNE */
        USART1_SendByte(data);           /* echo back */

        switch (data)
        {
            case '1':
                BEEP_ON();
                USART1_SendStr("\r\n[BEEP ON]\r\n");
                break;
            case '2':
                BEEP_OFF();
                USART1_SendStr("\r\n[BEEP OFF]\r\n");
                break;
            case '3':
                LED_ON();
                USART1_SendStr("\r\n[LED ON]\r\n");
                break;
            case '4':
                LED_OFF();
                USART1_SendStr("\r\n[LED OFF]\r\n");
                break;
            default:
                break;
        }
    }
}

int main(void)
{
    USART1_Init();

    USART1_SendStr("\r\n=== USART1 CMD CONTROL READY ===\r\n");
    USART1_SendStr("115200 8N1 | 1:BEEP ON  2:BEEP OFF  3:LED ON  4:LED OFF\r\n");

    while (1)
    {
        /* all work is done in the USART1 receive interrupt */
    }
}
