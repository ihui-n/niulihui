/**
 * key.c - Key driver (K1 / K2) with non-blocking 20 ms debounce.
 * Uses the SysTick millisecond time base; no blocking delay is used.
 */
#include "key.h"
#include "systick.h"

typedef struct
{
    uint8_t  stable;      /* debounced level */
    uint8_t  last_raw;    /* last raw sample */
    uint8_t  edge;        /* pending press edge */
    uint32_t change_tick; /* time of the last raw-level change */
} key_t;

static key_t k1;
static key_t k2;

static void KEY_InitOne(key_t *k)
{
    k->stable      = 0U;
    k->last_raw    = 0U;
    k->edge        = 0U;
    k->change_tick = 0U;
}

static void KEY_ProcessOne(key_t *k, uint8_t raw, uint32_t now)
{
    if (raw != k->last_raw)
    {
        k->last_raw    = raw;
        k->change_tick = now;
    }

    if ((uint32_t)(now - k->change_tick) >= KEY_DEBOUNCE_MS)
    {
        if (raw != k->stable)
        {
            k->stable = raw;
            if (k->stable == 1U)
            {
                k->edge = 1U;   /* stable press edge */
            }
        }
    }
}

static uint8_t KEY_TakeEdge(key_t *k)
{
    uint8_t e = k->edge;
    k->edge = 0U;
    return e;
}

void KEY_Init(void)
{
    GPIO_InitTypeDef gpio;

    KEY_InitOne(&k1);
    KEY_InitOne(&k2);

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOC, ENABLE);

    gpio.GPIO_Mode  = GPIO_Mode_IN_FLOATING;
    gpio.GPIO_Speed = GPIO_Speed_50MHz;

    gpio.GPIO_Pin = K1_PIN;
    GPIO_Init(K1_GPIO, &gpio);

    gpio.GPIO_Pin = K2_PIN;
    GPIO_Init(K2_GPIO, &gpio);
}

void KEY_Process(void)
{
    uint32_t now = SysTick_GetTick();

    KEY_ProcessOne(&k1, K1_IS_PRESSED() ? 1U : 0U, now);
    KEY_ProcessOne(&k2, K2_IS_PRESSED() ? 1U : 0U, now);
}

uint8_t KEY1_PressEdge(void)
{
    return KEY_TakeEdge(&k1);
}

uint8_t KEY2_PressEdge(void)
{
    return KEY_TakeEdge(&k2);
}

uint8_t KEY1_IsDown(void)
{
    return k1.stable;
}

uint8_t KEY2_IsDown(void)
{
    return k2.stable;
}
