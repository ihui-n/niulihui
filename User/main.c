/**
 * Board : FireBunny / Wildfire STM32F103ZE (Badao V2)
 * Lib   : STM32F10x Standard Peripheral Library
 *
 * Function:
 *   K1 (PA0) : toggle LED. Press once = on, press again = off.
 *   K2 (PC13): control buzzer. By default press once = continuous beep,
 *              press again = stop. Set K2_LATCH_MODE to 0 for hold-to-beep.
 *
 * Hardware (Badao V2 schematic):
 *   K1     -> PA0, pressed = high
 *   K2     -> PC13, pressed = high
 *   LED_R  -> PB5, low level turns on
 *   LED_G  -> PB0, low level turns on
 *   LED_B  -> PB1, low level turns on
 *   BEEP   -> PC0, high level turns on
 */

#include "stm32f10x.h"

/* 1 = toggle buzzer by K2, 0 = beep while K2 is held */
#define K2_LATCH_MODE    1

/* ---------------- Keys ---------------- */
#define K1_GPIO          GPIOA
#define K1_PIN           GPIO_Pin_0
#define K1_IS_PRESSED()  (GPIO_ReadInputDataBit(K1_GPIO, K1_PIN) == Bit_SET)

#define K2_GPIO          GPIOC
#define K2_PIN           GPIO_Pin_13
#define K2_IS_PRESSED()  (GPIO_ReadInputDataBit(K2_GPIO, K2_PIN) == Bit_SET)

/* ---------------- LED: use red LED PB5 ---------------- */
#define LED_GPIO         GPIOB
#define LED_PIN          GPIO_Pin_5
#define LED_ON()         GPIO_ResetBits(LED_GPIO, LED_PIN)
#define LED_OFF()        GPIO_SetBits(LED_GPIO, LED_PIN)
#define LED_TOGGLE()     (LED_GPIO->ODR ^= (uint32_t)LED_PIN)

/* ---------------- Buzzer: PC0, high level = on ---------------- */
#define BEEP_GPIO        GPIOC
#define BEEP_PIN         GPIO_Pin_0
#define BEEP_ON()        GPIO_SetBits(BEEP_GPIO, BEEP_PIN)
#define BEEP_OFF()       GPIO_ResetBits(BEEP_GPIO, BEEP_PIN)

/**
 * @brief  Millisecond delay using SysTick polling, no interrupt handler needed.
 */
static void Delay_ms(uint32_t ms)
{
    while (ms > 0U)
    {
        SysTick->LOAD = (SystemCoreClock / 1000UL) - 1UL;
        SysTick->VAL  = 0UL;
        SysTick->CTRL = SysTick_CTRL_ENABLE_Msk;

        while ((SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk) == 0UL)
        {
            /* wait until 1 ms elapsed */
        }

        SysTick->CTRL = 0UL;
        ms--;
    }
}

/**
 * @brief  Initialize GPIO for keys, LED and buzzer.
 */
static void GPIO_Config(void)
{
    GPIO_InitTypeDef gpio;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA |
                           RCC_APB2Periph_GPIOB |
                           RCC_APB2Periph_GPIOC, ENABLE);

    /* K1 PA0 / K2 PC13: floating input, external pull-down + RC debounce */
    gpio.GPIO_Mode  = GPIO_Mode_IN_FLOATING;
    gpio.GPIO_Speed = GPIO_Speed_50MHz;

    gpio.GPIO_Pin = K1_PIN;
    GPIO_Init(K1_GPIO, &gpio);

    gpio.GPIO_Pin = K2_PIN;
    GPIO_Init(K2_GPIO, &gpio);

    /* RGB LED on PB5/PB0/PB1, common anode: low level turns on */
    gpio.GPIO_Mode  = GPIO_Mode_Out_PP;
    gpio.GPIO_Speed = GPIO_Speed_50MHz;
    gpio.GPIO_Pin   = GPIO_Pin_5 | GPIO_Pin_0 | GPIO_Pin_1;
    GPIO_Init(GPIOB, &gpio);

    /* Buzzer PC0 */
    gpio.GPIO_Pin = BEEP_PIN;
    GPIO_Init(BEEP_GPIO, &gpio);

    /* all LEDs off, buzzer off */
    GPIO_SetBits(GPIOB, GPIO_Pin_5 | GPIO_Pin_0 | GPIO_Pin_1);
    BEEP_OFF();
}

int main(void)
{
    uint8_t k1_filter = 0U;
    uint8_t k2_filter = 0U;
    uint8_t k1_down   = 0U;
    uint8_t k2_down   = 0U;
    uint8_t k1_last   = 0U;
    uint8_t k2_last   = 0U;
#if K2_LATCH_MODE
    uint8_t beep_state = 0U;
#endif

    GPIO_Config();

    while (1)
    {
        /* 4 consecutive samples = pressed, about 20 ms debounce */
        k1_filter = (uint8_t)((k1_filter << 1) | (K1_IS_PRESSED() ? 1U : 0U));
        k2_filter = (uint8_t)((k2_filter << 1) | (K2_IS_PRESSED() ? 1U : 0U));

        k1_down = ((k1_filter & 0x0FU) == 0x0FU) ? 1U : 0U;
        k2_down = ((k2_filter & 0x0FU) == 0x0FU) ? 1U : 0U;

        /* K1 rising edge: toggle LED */
        if ((k1_down == 1U) && (k1_last == 0U))
        {
            LED_TOGGLE();
        }
        k1_last = k1_down;

#if K2_LATCH_MODE
        /* K2: press once to start continuous beep, press again to stop */
        if ((k2_down == 1U) && (k2_last == 0U))
        {
            beep_state = (uint8_t)!beep_state;
            if (beep_state == 1U)
            {
                BEEP_ON();
            }
            else
            {
                BEEP_OFF();
            }
        }
#else
        /* K2: beep while held */
        if (k2_down != k2_last)
        {
            if (k2_down == 1U)
            {
                BEEP_ON();
            }
            else
            {
                BEEP_OFF();
            }
        }
#endif
        k2_last = k2_down;

        Delay_ms(5U);
    }
}

/*********************************************END OF FILE**********************/
