/**
 * 主任务: 时间片轮询调度器
 * 每 10ms 授权一个子任务运行, 5 个子任务轮转。
 * 主任务优先级最高, 通知后立即 vTaskDelay 让出时间片,
 * 被授权的子任务在该 10ms 窗口内执行一轮然后重新阻塞。
 */
#include "task_config.h"

void Task_Main(void *arg)
{
    (void)arg;
    uint8_t i = 0;

    for (;;) {
        xTaskNotifyGive(slaveTasks[i]);       /* 授权第 i 个子任务 */
        i = (uint8_t)((i + 1U) % SLAVE_COUNT);
        vTaskDelay(pdMS_TO_TICKS(TIME_SLICE_MS)); /* 让出 10ms 时间片 */
    }
}
