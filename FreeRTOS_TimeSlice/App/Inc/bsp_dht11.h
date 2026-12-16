#ifndef __BSP_DHT11_H
#define __BSP_DHT11_H

#include "main.h"
#include "task_config.h"

void DHT11_Init(void);
uint8_t DHT11_Read(DhtData_t *out);   /* 0:OK 1:NULL 2:no-response 3:checksum */

#endif /* __BSP_DHT11_H */
