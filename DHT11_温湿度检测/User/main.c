/**
 * 野火指南者 STM32F103VET6 —— 室内温湿度检测程序
 * 传感器：DHT11（板载接口，数据线 PE6）
 * 输出 1：USART1(PA9/PA10) 115200 -> CH340 -> 野火多功能调试助手
 * 输出 2：板载 ILI9341 LCD（FSMC）实时显示
 * 采样间隔：2 秒（DHT11 要求 >=2s）
 */
#include "stm32f10x.h"
#include "delay.h"
#include "usart.h"
#include "dht11.h"
#include "lcd.h"

static void LCD_ShowHeading(void)
{
    LCD_Clear(BLACK);
    LCD_DrawRect(4, 4, LCD_W - 5, LCD_H - 5, CYAN);
    LCD_DrawString(16, 24, "INDOOR TEMP / HUMI", WHITE, BLACK, 2);
    LCD_DrawString(16, 72, "SENSOR: DHT11   PE6", GREEN, BLACK, 1);
    LCD_DrawRect(12, 100, LCD_W - 13, 250, BLUE);
}

static void LCD_ShowValue(uint8_t humi_int, uint8_t humi_deci,
                          uint8_t temp_int, uint8_t temp_deci)
{
    char buf[40];

    /* 温度：整数部分 + 小数部分 */
    if (temp_int >= 100) {
        LCD_DrawString(24, 124, "TEMP: --.- C", RED, BLACK, 2);
    } else {
        uint16_t tmp = (uint16_t)temp_int * 10 + temp_deci;
        uint8_t t10 = (uint8_t)(tmp / 100);
        uint8_t t1  = (uint8_t)((tmp / 10) % 10);
        uint8_t t0  = (uint8_t)(tmp % 10);
        buf[0] = 'T'; buf[1] = 'E'; buf[2] = 'M'; buf[3] = 'P'; buf[4] = ':'; buf[5] = ' ';
        buf[6] = t10 ? (char)('0' + t10) : ' ';
        buf[7] = (char)('0' + t1);
        buf[8] = '.';
        buf[9] = (char)('0' + t0);
        buf[10] = ' '; buf[11] = 'C'; buf[12] = 0;
        LCD_DrawString(24, 124, buf, YELLOW, BLACK, 2);
    }

    /* 湿度：整数部分 + 小数部分 */
    {
        uint16_t tmp = (uint16_t)humi_int * 10 + humi_deci;
        uint8_t h10 = (uint8_t)(tmp / 100);
        uint8_t h1  = (uint8_t)((tmp / 10) % 10);
        uint8_t h0  = (uint8_t)(tmp % 10);
        buf[0] = 'H'; buf[1] = 'U'; buf[2] = 'M'; buf[3] = 'I'; buf[4] = ':'; buf[5] = ' ';
        buf[6] = h10 ? (char)('0' + h10) : ' ';
        buf[7] = (char)('0' + h1);
        buf[8] = '.';
        buf[9] = (char)('0' + h0);
        buf[10] = ' '; buf[11] = '%'; buf[12] = 0;
        LCD_DrawString(24, 180, buf, CYAN, BLACK, 2);
    }

    LCD_DrawString(24, 260, "UPDATE EVERY 2 SEC", WHITE, BLACK, 1);
}

int main(void)
{
    DHT11_Data_TypeDef dht;
    uint8_t ret;
    uint16_t count = 0;

    delay_init();
    USART1_Init(USART1_BAUD);
    DHT11_Init();
    LCD_Init();
    LCD_ShowHeading();

    printf("\r\n========================================\r\n");
    printf("  Fire Guide STM32F103VET6 - DHT11 Test\r\n");
    printf("  DHT11 DATA -> PE6, UART1 115200\r\n");
    printf("========================================\r\n");

    while (1) {
        ret = DHT11_Read_TempAndHumidity(&dht);
        if (ret == 0) {
            printf("\r\n[OK] DHT11 read success, count=%d\r\n", count++);
            printf("Humidity : %d.%d %%RH\r\n", dht.humi_int, dht.humi_deci);
            printf("Temperature : %d.%d C\r\n", dht.temp_int, dht.temp_deci);
            printf("Checksum : 0x%02X\r\n", dht.check_sum);
            LCD_ShowValue(dht.humi_int, dht.humi_deci, dht.temp_int, dht.temp_deci);
        } else {
            printf("\r\n[ERROR] DHT11 read failed (code=%d). ", ret);
            printf("Check wiring: VCC 3V3, GND, DATA->PE6\r\n");
            LCD_DrawString(24, 124, "READ ERROR", RED, BLACK, 2);
            LCD_DrawString(24, 180, "CHECK WIRES", RED, BLACK, 2);
        }
        delay_ms(2000);
    }
}
