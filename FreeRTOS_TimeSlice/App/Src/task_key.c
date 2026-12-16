/* 按键子任务: KEY1 切换 LED 颜色, KEY2 触发蜂鸣器短鸣 */
#include "task_config.h"
#include "bsp_io.h"

void Task_Key(void *arg)
{
    (void)arg;
    uint8_t k1Prev = 0, k2Prev = 0;
    uint8_t k1Down, k2Down;

    for (;;) {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

        k1Down = KEY1_DOWN() ? 1U : 0U;
        k2Down = KEY2_DOWN() ? 1U : 0U;

        if (k1Down && !k1Prev) {
            g_ledColor = (LedColor_t)((uint8_t)g_ledColor + 1U);
            if ((uint8_t)g_ledColor > (uint8_t)LC_BLUE) g_ledColor = LC_RED;
            log_printf("[KEY1] LED color -> %d\r\n", (int)g_ledColor);
        }
        if (k2Down && !k2Prev) {
            g_beepCmd = BEEP_ONCE;
            log_printf("[KEY2] beep once\r\n");
        }
        k1Prev = k1Down;
        k2Prev = k2Down;
    }
}
