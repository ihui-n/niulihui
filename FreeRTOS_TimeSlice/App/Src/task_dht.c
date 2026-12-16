/* DHT11 子任务: 被授权时按周期/强制请求采集一次 */
#include "task_config.h"
#include "bsp_dht11.h"

#define SAMPLE_PERIOD_MS  2000
#define SLAVE_CYCLE_MS    (TIME_SLICE_MS * SLAVE_COUNT)  /* 50ms */

void Task_Dht(void *arg)
{
    (void)arg;
    uint32_t cnt = 0;
    const uint32_t period = SAMPLE_PERIOD_MS / SLAVE_CYCLE_MS;

    DHT11_Init();
    g_dht.valid = 0;

    for (;;) {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

        if (g_dhtForce || cnt >= period) {
            DhtData_t tmp;
            cnt = 0;
            g_dhtForce = 0;
            if (DHT11_Read(&tmp) == 0U) {
                g_dht = tmp;
            } else {
                g_dht.valid = 0;
            }
        } else {
            cnt++;
        }
    }
}
