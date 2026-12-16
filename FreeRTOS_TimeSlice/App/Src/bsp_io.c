#include "bsp_io.h"
#include "queue.h"

UART_HandleTypeDef huart1;
uint8_t g_rxByte;

static GPIO_TypeDef *const ledPort[3] = { LED_R_PORT, LED_G_PORT, LED_B_PORT };
static const uint16_t ledPin[3] = { LED_R_PIN, LED_G_PIN, LED_B_PIN };

void LED_Init(void)
{
    GPIO_InitTypeDef g;
    LED_CLK();
    g.Pin = LED_R_PIN | LED_G_PIN | LED_B_PIN;
    g.Mode = GPIO_MODE_OUTPUT_PP;
    g.Pull = GPIO_NOPULL;
    g.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOB, &g);
    LED_AllOff();
}

void LED_Set(LedColor_t c, GPIO_PinState st)
{
    if ((uint8_t)c < 3U) HAL_GPIO_WritePin(ledPort[c], ledPin[c], st);
}

void LED_AllOff(void)
{
    LED_Set(LC_RED, LED_OFF);
    LED_Set(LC_GREEN, LED_OFF);
    LED_Set(LC_BLUE, LED_OFF);
}

void BEEP_Init(void)
{
    GPIO_InitTypeDef g;
    BEEP_CLK();
    g.Pin = BEEP_PIN;
    g.Mode = GPIO_MODE_OUTPUT_PP;
    g.Pull = GPIO_NOPULL;
    g.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(BEEP_PORT, &g);
    BEEP_Set(BEEP_OFF_LVL);
}

void BEEP_Set(GPIO_PinState st)
{
    HAL_GPIO_WritePin(BEEP_PORT, BEEP_PIN, st);
}

void KEY_Init(void)
{
    GPIO_InitTypeDef g;
    KEY1_CLK();
    KEY2_CLK();
    g.Mode = GPIO_MODE_INPUT;
    g.Speed = GPIO_SPEED_FREQ_HIGH;

    g.Pin = KEY1_PIN;
    g.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(KEY1_PORT, &g);

    g.Pin = KEY2_PIN;
    g.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(KEY2_PORT, &g);
}

void USART1_Init(void)
{
    GPIO_InitTypeDef g;
    UART_CLK();
    UART_GPIO_CLK();

    g.Pin = UART_TX_PIN;
    g.Mode = GPIO_MODE_AF_PP;
    g.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(UART_TX_PORT, &g);

    g.Pin = UART_RX_PIN;
    g.Mode = GPIO_MODE_INPUT;
    g.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(UART_RX_PORT, &g);

    huart1.Instance = UART_SYNC;
    huart1.Init.BaudRate = UART_BAUD;
    huart1.Init.WordLength = UART_WORDLENGTH_8B;
    huart1.Init.StopBits = UART_STOPBITS_1;
    huart1.Init.Parity = UART_PARITY_NONE;
    huart1.Init.Mode = UART_MODE_TX_RX;
    huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart1.Init.OverSampling = UART_OVERSAMPLING_16;
    if (HAL_UART_Init(&huart1) != HAL_OK) Error_Handler();

    HAL_NVIC_SetPriority(USART1_IRQn, 6, 0);
    HAL_NVIC_EnableIRQ(USART1_IRQn);
    HAL_UART_Receive_IT(&huart1, &g_rxByte, 1);
}

void USART1_SendStr(const char *s)
{
    while (*s) HAL_UART_Transmit(&huart1, (uint8_t *)s++, 1, HAL_MAX_DELAY);
}

/* ISR 收到字节入队, 再重新使能接收 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *h)
{
    if (h->Instance == UART_SYNC) {
        BaseType_t hi = pdFALSE;
        if (qUartRx != NULL) xQueueSendFromISR(qUartRx, &g_rxByte, &hi);
        portYIELD_FROM_ISR(hi);
        HAL_UART_Receive_IT(&huart1, &g_rxByte, 1);
    }
}
