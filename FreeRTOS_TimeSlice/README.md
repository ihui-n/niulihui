# FreeRTOS 主任务 + 五子任务时间片调度

野火指南者 STM32F103VET6 + FreeRTOS Kernel V11.3.2。
把 DHT11、红绿灯(RGB-LED)、蜂鸣器、按键、串口五个功能各做成一个子任务，由一个主任务用 10ms 时间片轮询控制。

## 一、调度机制（核心）

```
主任务 Task_Main (优先级 6, 最高)
   |  每 10ms 通知一个子任务, 然后 vTaskDelay(10ms) 让出时间片
   v
   +--> LED  --> BEEP --> KEY --> UART --> DHT --> LED ...（循环）
        ↑子任务平时阻塞在 ulTaskNotifyTake, 被授权才跑一轮
```

- **主任务**：`for(;;){ xTaskNotifyGive(slaveTasks[i]); i=(i+1)%5; vTaskDelay(10ms); }`
- **子任务**：`for(;;){ ulTaskNotifyTake(pdTRUE, portMAX_DELAY); /* 执行一轮 */ }`
- 5 个子任务优先级相同(4)，靠主任务逐个授权，不会同时运行，共享数据无需加锁。
- 每个子任务每 50ms 获得一次执行机会（轮一圈 = 5×10ms），单次执行远小于 10ms。
- 内核自动时间片轮转已关闭（`configUSE_TIME_SLICING=0`），时间分配完全由主任务掌控。

> 说明：这是"协作式时间片"——主任务精确控制每个子任务的运行时机与 10ms 节拍，比纯自动轮转更可控，也便于作业讲解。

## 二、五个子任务

| 子任务 | 引脚 | 功能 |
|---|---|---|
| Task_Led | R=PB5 G=PB0 B=PB1 | 按当前颜色慢闪，KEY1 切换 R→G→B→灭 |
| Task_Beep | PA8 | 长鸣/关闭/短鸣一次，KEY2 触发短鸣 |
| Task_Key | KEY1=PA0 KEY2=PC13 | 按键扫描(50ms 轮询天然消抖) |
| Task_Uart | TX=PA9 RX=PA10 | 命令解析 + 温湿度上报串口 |
| Task_Dht | DATA=PE6 | 单总线采集温湿度，2s 周期或 `dht` 命令触发 |

## 三、DHT11 驱动要点（bsp_dht11.c）

- 供电 3.3V，数据线 PE6，需 4.7kΩ 上拉电阻（多数模块已自带）。
- 单总线时序：主机拉低 18ms → 拉高 30us → 切换输入 → 读 5 字节(40bit)。
- **校验**：`湿度整数+湿度小数+温度整数+温度小数` 低 8 位 == 校验和字节，不符返回 3。
- **NULL 指针保护**：`out==NULL` 直接返回 1。
- 返回值：`0=成功 1=空指针 2=无响应 3=校验失败`。
- us 延时用 DWT 周期计数器（72MHz 下精确）；读 40bit 时用 `taskENTER_CRITICAL()` 关中断防时序被打断。
- 采集成功后由 UART 子任务打印：`[DHT11] Temp=25.0 C  Hum=60.0 %`。

## 四、串口命令（115200）

```
led red | green | blue | off     设置 LED
beep on | off | beep             蜂鸣器长鸣/关/短鸣一次
dht                              立即采集一次温湿度
help                             帮助菜单
```

## 五、工程结构与编译

```
FreeRTOS_TimeSlice/
├── Core/Inc/   main.h(引脚宏) FreeRTOSConfig.h task_config.h(调度契约) stm32f1xx_it.h
├── Core/Src/   main.c(对象/任务创建) stm32f1xx_it.c
├── App/Inc/    bsp_io.h bsp_dht11.h
├── App/Src/    bsp_io.c bsp_dht11.c
│               task_main.c(主调度) task_led.c task_beep.c task_key.c task_uart.c task_dht.c
└── FreeRTOS/   V11.3.2 内核源码
```

需加入编译的 `.c`（共 15 个）：
```
内核: FreeRTOS/{tasks,queue,list,event_groups,stream_buffer,timers}.c
      FreeRTOS/portable/GCC/ARM_CM3/port.c
      FreeRTOS/portable/MemMang/heap_4.c
工程: Core/Src/{main,stm32f1xx_it}.c
      App/Src/{bsp_io,bsp_dht11,task_main,task_led,task_beep,task_key,task_uart,task_dht}.c
```
Include Path：
```
Core/Inc
App/Inc
FreeRTOS/include
FreeRTOS/portable/GCC/ARM_CM3
```

步骤：CubeMX 建 F103VET6 工程(HSE 8MHz→72MHz，USART1 使能中断)，**不要**添加 FreeRTOS 中间件(已内置)，删掉自动生成的 SysTick/PendSV/SVC 中断定义，加入上述源文件与路径即可编译。

## 六、接线

| 模块 | 接法 |
|---|---|
| DHT11 | VCC→3.3V，GND→GND，DATA→PE6（DATA 与 VCC 间加 4.7kΩ 上拉，模块自带则免接） |
| 蜂鸣器 | 板载 PA8 |
| RGB-LED | 板载 PB5/PB0/PB1 |
| 按键 | 板载 KEY1(PA0)/KEY2(PC13) |
| 串口 | USB 转串口 PA9/PA10，115200 |

## 七、验证说明

已做括号配对、全局符号唯一性、6 个任务定义/注册一致性静态检查，全部 PASS。
本环境无 ARM 交叉编译器，未做真机编译；按第五节配置导入 Keil/CubeIDE 即可编译烧录。
