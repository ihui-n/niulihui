/*=============================================================================
 * USART1 Command Control + SysTick Traffic Light
 * -----------------------------------------------------------------------------
 * Target : Wildfire "Zhinan" STM32F103VET6 (Cortex-M3, 72MHz HSE 8MHz x9)
 *
 * Hardware (confirmed from schematic & board drivers):
 *   USART1 : PA9=TX, PA10=RX, 115200-8-N-1
 *   Buzzer : PA8, active HIGH
 *   RGB LED: common anode, PB5=RED / PB0=GREEN / PB1=BLUE, LOW level = ON
 *
 * Two tasks in ONE firmware:
 *   Task 1 (USART1 RX interrupt): manual commands sent from serial terminal
 *       '1' -> buzzer ON
 *       '2' -> buzzer OFF
 *       '3' -> LED ON   (manual mode: RED on / GREEN off)
 *       '4' -> LED OFF  (manual mode: all LEDs off)
 *       '5' -> resume AUTO mode (RED/GREEN alternate blink every 500 ms)
 *       any other char is echoed back unchanged
 *
 *   Task 2 (SysTick 1 ms hardware time base): precise traffic light
 *       In AUTO mode (default at power-on) RED and GREEN alternate
 *       every 500 ms. Driven by the Cortex-M3 SysTick timer, so the
 *       500 ms interval is NOT affected by the main-loop workload.
 *
 * Note: commands 3/4 and the traffic light share the same LEDs.
 *       3/4 switch to MANUAL mode (blinking pauses); 5 switches back.
 *===========================================================================*/
#include "stm32f10x.h"

/* SystemCoreClock is defined in system_stm32f10x.c (= 72 MHz here) */
extern uint32_t SystemCoreClock;

/* BRR for 72 MHz PCLK2 / 115200 = 39.0625 -> 0x0271 */
#define USART1_BRR_115200  ((uint16_t)0x0271)

/* APB2ENR: AFIO(bit0) | GPIOA(bit2) | GPIOB(bit3) | USART1(bit14) */
#define RCC_APB2_MASK      (0x00000001UL | 0x00000004UL | 0x00000008UL | 0x00004000UL)

/* CR1: UE(13) | TE(3) | RE(2) | RXNEIE(5) */
#define USART1_CR1_MASK    (0x00002000UL | 0x00000008UL | 0x00000004UL | 0x00000020UL)

/* Buzzer on PA8: high level = ON */
#define BEEP_ON()          (GPIOA->BSRR = (1UL << 8))
#define BEEP_OFF()         (GPIOA->BRR  = (1UL << 8))

/* Traffic light: PB5=RED, PB0=GREEN, common anode -> LOW level = ON.
 * BSRR/BRR writes are atomic, so USART1_IRQ and SysTick_IRQ can safely
 * touch the same port without reader-modify-write races. */
#define RED_ON()           (GPIOB->BRR  = (1UL << 5))
#define RED_OFF()          (GPIOB->BSRR = (1UL << 5))
#define GREEN_ON()         (GPIOB->BRR  = (1UL << 0))
#define GREEN_OFF()        (GPIOB->BSRR = (1UL << 0))
#define ALL_LED_OFF()      (GPIOB->BSRR = (1UL << 5) | (1UL << 0))

/* Traffic-light operating mode */
#define TL_MODE_AUTO       0U     /* SysTick drives RED/GREEN blink */
#define TL_MODE_MANUAL     1U     /* serial commands drive the LEDs */
#define BLINK_MS           500U    /* toggle interval in milliseconds */

static volatile uint8_t  g_tl_mode  = TL_MODE_AUTO;
static volatile uint8_t  g_red_on   = 1U;   /* in AUTO mode: currently RED on? */
static volatile uint32_t g_ms_count = 0U;   /* incremented every 1 ms by SysTick */

/*-----------------------------------------------------------------------------
 * SysTick_Handler - 1 ms hardware time base.
 * Only toggles GPIO in AUTO mode; no software delay loops are used,
 * therefore the 500 ms interval stays precise even if the main loop is busy.
 *---------------------------------------------------------------------------*/
void SysTick_Handler(void)
{
    if (g_tl_mode == TL_MODE_AUTO)
    {
        g_ms_count++;
        if (g_ms_count >= BLINK_MS)
        {
            g_ms_count = 0U;
            g_red_on = (g_red_on == 0U) ? 1U : 0U;
            if (g_red_on != 0U)
            {
                RED_ON();
                GREEN_OFF();
            }
            else
            {
                RED_OFF();
                GREEN_ON();
            }
        }
    }
}

static void Output_GPIO_Init(void)
{
    /* PA8: buzzer, general push-pull 50MHz -> CRH[3:0] = 0x3 */
    GPIOA->CRH &= ~(0x0FUL << 0);
    GPIOA->CRH |=  (0x03UL << 0);
    BEEP_OFF();

    /* PB0 (GREEN) / PB5 (RED): push-pull 50MHz, both OFF at power-on.
     * CRL: PB0 -> bits[3:0], PB5 -> bits[23:20] */
    GPIOB->CRL &= ~((0x0FUL << 0) | (0x0FUL << 20));
    GPIOB->CRL |=  ((0x03UL << 0) | (0x03UL << 20));
    ALL_LED_OFF();
}

static void USART1_Init(void)
{
    RCC->APB2ENR |= RCC_APB2_MASK;
    Output_GPIO_Init();

    /* PA9 = AF push-pull 50MHz (0xB), PA10 = floating input (0x4) */
    GPIOA->CRH &= ~((0x0FUL << 4) | (0x0FUL << 8));
    GPIOA->CRH |=  ((0x0BUL << 4) | (0x04UL << 8));

    USART1->BRR = USART1_BRR_115200;
    USART1->CR1 = USART1_CR1_MASK;

    /* NVIC: USART1_IRQn = 37 -> ISER[1], bit 5 */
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

/* USART1 RX interrupt: echo the char, then run commands 1..5. */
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
                g_tl_mode  = TL_MODE_MANUAL;
                g_ms_count = 0U;
                RED_ON();
                GREEN_OFF();
                g_red_on = 1U;
                USART1_SendStr("\r\n[LED ON] manual: RED on / GREEN off\r\n");
                break;
            case '4':
                g_tl_mode  = TL_MODE_MANUAL;
                g_ms_count = 0U;
                ALL_LED_OFF();
                USART1_SendStr("\r\n[LED OFF] manual: all LEDs off\r\n");
                break;
            case '5':
                g_tl_mode  = TL_MODE_AUTO;
                g_ms_count = 0U;
                RED_ON();
                GREEN_OFF();
                g_red_on = 1U;
                USART1_SendStr("\r\n[AUTO MODE] RED/GREEN blink every 500ms\r\n");
                break;
            default:
                break;
        }
    }
}

int main(void)
{
    USART1_Init();

    /* Hand the LEDs over to the AUTO (traffic-light) task. */
    RED_ON();
    GREEN_OFF();
    g_red_on  = 1U;
    g_tl_mode = TL_MODE_AUTO;

    /* SysTick: SystemCoreClock = 72 MHz, /1000 -> precise 1 ms tick. */
    if (SysTick_Config(SystemCoreClock / 1000U) != 0U)
    {
        for (;;) { }   /* reload value impossible - halt */
    }

    USART1_SendStr("\r\n=== USART1 CMD + SYSTICK TRAFFIC LIGHT READY ===\r\n");
    USART1_SendStr("115200 8N1 | SysTick 1ms, RED/GREEN toggle every 500ms\r\n");
    USART1_SendStr("1:BEEP ON  2:BEEP OFF  3:LED ON  4:LED OFF  5:AUTO BLINK\r\n");

    while (1)
    {
        /* Task 1 runs in USART1_IRQHandler, Task 2 runs in SysTick_Handler. */
    }
}
