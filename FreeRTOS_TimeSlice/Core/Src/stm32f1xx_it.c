#include "main.h"
#include "stm32f1xx_it.h"
#include "bsp_io.h"

void NMI_Handler(void)       { for (;;) {} }
void HardFault_Handler(void) { for (;;) {} }
void MemManage_Handler(void) { for (;;) {} }
void BusFault_Handler(void)  { for (;;) {} }
void UsageFault_Handler(void){ for (;;) {} }
void DebugMon_Handler(void)  {}

void USART1_IRQHandler(void)
{
    HAL_UART_IRQHandler(&huart1);
}
