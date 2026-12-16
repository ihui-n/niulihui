/* 蜂鸣器子任务: 处理长鸣/关闭/短鸣一次 */
#include "task_config.h"
#include "bsp_io.h"

void Task_Beep(void *arg)
{
    (void)arg;
    BeepCmd_t last = BEEP_IDLE;
    uint8_t onceCnt = 0;

    for (;;) {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

        switch (g_beepCmd) {
            case BEEP_ON:
                BEEP_Set(BEEP_ON_LVL);
                break;
            case BEEP_OFF:
                BEEP_Set(BEEP_OFF_LVL);
                break;
            case BEEP_ONCE:
                if (last != BEEP_ONCE) { BEEP_Set(BEEP_ON_LVL); onceCnt = 2U; }
                if (onceCnt && --onceCnt == 0U) { BEEP_Set(BEEP_OFF_LVL); g_beepCmd = BEEP_IDLE; }
                break;
            default:
                break;
        }
        last = g_beepCmd;
    }
}
