/* LED 子任务: 被主任务授权一轮, 按当前颜色慢闪 (每 5 轮翻转一次) */
#include "task_config.h"
#include "bsp_io.h"

void Task_Led(void *arg)
{
    (void)arg;
    uint8_t ticks = 0;
    uint8_t shown = 0;

    for (;;) {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);   /* 等待主任务授权 */

        if (g_ledColor == LC_OFF) {
            if (shown) { LED_AllOff(); shown = 0; }
            continue;
        }

        if (++ticks >= 5U) {                        /* 5 * 50ms = 250ms 翻转 */
            ticks = 0;
            LED_AllOff();
            LED_Set(g_ledColor, shown ? LED_OFF : LED_ON);
            shown = (uint8_t)!shown;
        }
    }
}
