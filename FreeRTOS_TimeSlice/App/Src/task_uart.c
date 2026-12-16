/* 串口子任务: 命令解析 + 温湿度上报 + 线程安全打印 */
#include "task_config.h"
#include "bsp_io.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

#define FRAME_LEN 48

void log_printf(const char *fmt, ...)
{
    char buf[128];
    va_list ap;
    xSemaphoreTake(muPrint, portMAX_DELAY);
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    USART1_SendStr(buf);
    xSemaphoreGive(muPrint);
}

static void print_help(void)
{
    log_printf("\r\n== FreeRTOS Time-Slice ==\r\n"
               "led red|green|blue|off\r\n"
               "beep on|off|beep\r\n"
               "dht   : sample now\r\n"
               "help  : this menu\r\n");
}

static void parse(char *cmd)
{
    while (*cmd == ' ' || *cmd == '\r' || *cmd == '\n') cmd++;
    char *p = cmd + strlen(cmd);
    while (p > cmd && (*(--p) == ' ' || *p == '\r' || *p == '\n')) *p = '\0';
    if (*cmd == '\0') return;

    if (!strncmp(cmd, "led ", 4)) {
        const char *a = cmd + 4;
        if (!strcmp(a, "red"))       g_ledColor = LC_RED;
        else if (!strcmp(a, "green"))g_ledColor = LC_GREEN;
        else if (!strcmp(a, "blue")) g_ledColor = LC_BLUE;
        else if (!strcmp(a, "off"))  g_ledColor = LC_OFF;
        else log_printf("? led arg\r\n");
    } else if (!strncmp(cmd, "beep ", 5)) {
        const char *a = cmd + 5;
        if (!strcmp(a, "on"))       g_beepCmd = BEEP_ON;
        else if (!strcmp(a, "off")) g_beepCmd = BEEP_OFF;
        else if (!strcmp(a, "beep"))g_beepCmd = BEEP_ONCE;
        else log_printf("? beep arg\r\n");
    } else if (!strcmp(cmd, "dht")) {
        g_dhtForce = 1;
    } else if (!strcmp(cmd, "help")) {
        print_help();
    } else {
        log_printf("? cmd: %s\r\n", cmd);
    }
}

void Task_Uart(void *arg)
{
    (void)arg;
    char frame[FRAME_LEN];
    uint8_t idx = 0, ch;
    uint8_t lastValid = 0;

    log_printf("[UART] ready, help for commands\r\n");
    print_help();

    for (;;) {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

        /* 排空接收队列并组帧 */
        while (xQueueReceive(qUartRx, &ch, 0) == pdTRUE) {
            if (ch == '\r' || ch == '\n') {
                if (idx) { frame[idx] = '\0'; parse(frame); idx = 0; }
            } else if (idx < FRAME_LEN - 1U) {
                frame[idx++] = (char)ch;
            } else {
                idx = 0;
            }
        }

        /* DHT11 采集成功 -> 串口打印一次 */
        if (g_dht.valid && !lastValid) {
            log_printf("[DHT11] Temp=%u.%u C  Hum=%u.%u %%\r\n",
                       g_dht.tempInt, g_dht.tempDec,
                       g_dht.humiInt, g_dht.humiDec);
            lastValid = 1;
        } else if (!g_dht.valid) {
            lastValid = 0;
        }
    }
}
