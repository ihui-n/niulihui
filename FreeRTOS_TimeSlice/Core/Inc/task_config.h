/**
 * @file  task_config.h
 * @brief 主任务 + 五子任务 轮询调度契约
 *
 * 调度模型：
 *   主任务(Task_Main)为最高优先级，每 10ms 用 xTaskNotifyGive 唤醒一个子任务，
 *   然后 vTaskDelay(10ms) 让出该时间片。子任务平时阻塞在 ulTaskNotifyTake，
 *   被授权后执行"一轮"工作随即重新阻塞。5 个子任务轮转，每个分得 10ms。
 */
#ifndef __TASK_CONFIG_H
#define __TASK_CONFIG_H

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"
#include <stdint.h>

/* ---- 时间片 ---- */
#define TIME_SLICE_MS           10

/* ---- 优先级：主任务最高，子任务次之 ---- */
#define PRIO_MAIN               6
#define PRIO_SLAVE              4

/* ---- 栈深度(word) ---- */
#define STK_MAIN                128
#define STK_DHT                 256
#define STK_LED                 128
#define STK_BEEP                128
#define STK_KEY                 128
#define STK_UART                256

/* ---- 子任务序号（主任务按此顺序轮询） ---- */
typedef enum {
    SLAVE_LED = 0,
    SLAVE_BEEP,
    SLAVE_KEY,
    SLAVE_UART,
    SLAVE_DHT,
    SLAVE_COUNT
} SlaveIdx_t;

/* ---- 全局状态（时间片串行访问，无并发写） ---- */
typedef enum { LC_OFF = 0, LC_RED, LC_GREEN, LC_BLUE } LedColor_t;

typedef struct {
    uint8_t humiInt, humiDec;
    uint8_t tempInt, tempDec;
    uint8_t valid;
} DhtData_t;

typedef enum { BEEP_IDLE = 0, BEEP_ON, BEEP_OFF, BEEP_ONCE } BeepCmd_t;

/* ---- 内核对象 ---- */
extern TaskHandle_t      hMain;
extern TaskHandle_t      slaveTasks[SLAVE_COUNT];
extern QueueHandle_t     qUartRx;      /* USART1 ISR -> UART 子任务 */
extern SemaphoreHandle_t muPrint;      /* 串口打印互斥 */

/* ---- 共享数据 ---- */
extern volatile LedColor_t  g_ledColor;
extern volatile BeepCmd_t   g_beepCmd;
extern volatile DhtData_t   g_dht;
extern volatile uint8_t     g_dhtForce;   /* 1=请求立即采集 */

/* ---- 任务入口 ---- */
void Task_Main(void *arg);
void Task_Led(void *arg);
void Task_Beep(void *arg);
void Task_Key(void *arg);
void Task_Uart(void *arg);
void Task_Dht(void *arg);

/* ---- 线程安全打印 ---- */
void log_printf(const char *fmt, ...);

#endif /* __TASK_CONFIG_H */
