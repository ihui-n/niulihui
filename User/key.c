/**
 * key.c - EXTI external-interrupt keys with non-blocking de-bounce.
 *
 * A rising edge means the key was pressed (board circuit pulls the GPIO
 * high on press). The 20 ms de-bounce uses the TIMER millisecond tick,
 * so no blocking delay is used anywhere.
 */
#include "key.h"
#include "timer.h"

static volatile uint32_t s_k1_last_irq = 0U;
static volatile uint32_t s_k2_last_irq = 0U;

static uint8_t KEY_DebounceIRQ(volatile uint32_t *last_irq)
{
    uint32_t now = TIMER_GetTick();

    if ((uint32_t)(now - *last_irq) < KEY_DEBOUNCE_MS)
    {
        return 0U;   /* within de-bounce window, ignore this edge */
    }

    *last_irq = now;
    return 1U;       /* accepted press */
}

void KEY_Init(void)
{
    GPIO_InitTypeDef gpio;
    EXTI_InitTypeDef exti;
    NVIC_InitTypeDef nvic;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOC |
                           RCC_APB2Periph_AFIO, ENABLE);

    /* GPIO: floating input, the board provides the pull resistors */
    gpio.GPIO_Mode  = GPIO_Mode_IN_FLOATING;
    gpio.GPIO_Speed = GPIO_Speed_50MHz;

    gpio.GPIO_Pin = K1_PIN;
    GPIO_Init(K1_GPIO, &gpio);

    gpio.GPIO_Pin = K2_PIN;
    GPIO_Init(K2_GPIO, &gpio);

    /* Route PA0 -> EXTI0 and PC13 -> EXTI13 */
    GPIO_EXTILineConfig(K1_GPIO_SRC, K1_PIN_SRC);
    GPIO_EXTILineConfig(K2_GPIO_SRC, K2_PIN_SRC);

    exti.EXTI_Line    = K1_EXTI_LINE | K2_EXTI_LINE;
    exti.EXTI_Mode    = EXTI_Mode_Interrupt;
    exti.EXTI_Trigger = EXTI_Trigger_Rising;   /* press = high level */
    exti.EXTI_LineCmd = ENABLE;
    EXTI_Init(&exti);

    nvic.NVIC_IRQChannelPreemptionPriority = 0x00;
    nvic.NVIC_IRQChannelSubPriority        = 0x00;
    nvic.NVIC_IRQChannelCmd                = ENABLE;

    nvic.NVIC_IRQChannel = K1_EXTI_IRQn;   /* EXTI0_IRQn */
    NVIC_Init(&nvic);

    nvic.NVIC_IRQChannel = K2_EXTI_IRQn;   /* EXTI15_10_IRQn */
    NVIC_Init(&nvic);
}

uint8_t KEY1_PressedIRQ(void)
{
    return KEY_DebounceIRQ(&s_k1_last_irq);
}

uint8_t KEY2_PressedIRQ(void)
{
    return KEY_DebounceIRQ(&s_k2_last_irq);
}
