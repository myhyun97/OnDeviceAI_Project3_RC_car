
#ifndef INC_MODE_H_
#define INC_MODE_H_

#include "stm32f4xx_hal.h"
#include "usart.h"
#include "move.h"

#define diff 15

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart);
void manual_mode();
void auto_mode();

#endif /* INC_MODE_H_ */
