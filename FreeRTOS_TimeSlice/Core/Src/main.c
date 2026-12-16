#include "main.h"
#include "bsp_io.h"
#include "bsp_dht11.h"

/* 内核对象 */
TaskHandle_t      hMain;
TaskHandle_t      slaveTasks[SLAVE_COUNT];
QueueHandle_t     qUartRx;
SemaphoreHandle_t muPrint;

/* 共享状态 */
volatile LedColor_t g_ledColor = LC_OFF;
volatile BeepCmd_t  g_beepCmd  = BEEP_IDLE;
volatile DhtData_t  g_dht      = {0, 0, 0, 0, 0};
volatile uint8_t    g_dhtForce = 0;

void SystemClock_Config(void)
{
    RCC_OscInitTypeDef osc = {0};
    RCC_ClkInitTypeDef clk = {0};
    osc.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    osc.HSEState = RCC_HSE_ON;
    osc.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
    osc.PLL.PLLState = RCC_PLL_ON;
    osc.PLL.PLLSource = RCC_PLLSOURCE_HSE;
    osc.PLL.PLLMUL = RCC_PLL_MUL9;
    if (HAL_RCC_OscConfig(&osc) != HAL_OK) Error_Handler();
    clk.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK |
                    RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    clk.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    clk.AHBCLKDivider = RCC_SYSCLK_DIV1;
    clk.APB1CLKDivider = RCC_HCLK_DIV2;
    clk.APB2CLKDivider = RCC_HCLK_DIV1;
    if (HAL_RCC_ClockConfig(&clk, FLASH_LATENCY_2) != HAL_OK) Error_Handler();
}

static void create_objects(void)
{
    qUartRx = xQueueCreate(32, sizeof(uint8_t));
    muPrint = xSemaphoreCreateMutex();
    configASSERT(qUartRx != NULL);
    configASSERT(muPrint != NULL);
}

static void create_tasks(void)
{
    /* 子任务优先级相同, 平时阻塞; 由主任务通知调度 */
    xTaskCreate(Task_Led,  "LED",  STK_LED,  NULL, PRIO_SLAVE, &slaveTasks[SLAVE_LED]);
    xTaskCreate(Task_Beep, "BEEP", STK_BEEP, NULL, PRIO_SLAVE, &slaveTasks[SLAVE_BEEP]);
    xTaskCreate(Task_Key,  "KEY",  STK_KEY,  NULL, PRIO_SLAVE, &slaveTasks[SLAVE_KEY]);
    xTaskCreate(Task_Uart, "UART", STK_UART, NULL, PRIO_SLAVE, &slaveTasks[SLAVE_UART]);
    xTaskCreate(Task_Dht,  "DHT",  STK_DHT,  NULL, PRIO_SLAVE, &slaveTasks[SLAVE_DHT]);
    /* 主任务优先级最高, 负责时间片授权 */
    xTaskCreate(Task_Main, "MAIN", STK_MAIN, NULL, PRIO_MAIN,  &hMain);
}

int main(void)
{
    HAL_Init();
    SystemClock_Config();

    LED_Init();
    BEEP_Init();
    KEY_Init();
    USART1_Init();

    create_objects();
    create_tasks();

    vTaskStartScheduler();

    for (;;) { }
}

/* 钩子 */
void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{
    (void)xTask; (void)pcTaskName;
    taskDISABLE_INTERRUPTS();
    BEEP_Set(BEEP_ON_LVL);
    for (;;) { }
}

void vApplicationMallocFailedHook(void)
{
    taskDISABLE_INTERRUPTS();
    for (;;) { }
}

void Error_Handler(void)
{
    __disable_irq();
    for (;;) { }
}

#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line) { (void)file; (void)line; }
#endif
