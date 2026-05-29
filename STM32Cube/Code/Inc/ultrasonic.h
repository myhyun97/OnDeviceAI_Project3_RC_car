
#ifndef INC_ULTRASONIC_H_
#define INC_ULTRASONIC_H_

#include "stm32f4xx_hal.h"
#include "tim.h"
#include "stdio.h"
#include "delay.h"

// 좌측 초음파 센서 트리거핀
#define TRIG_PORT1 GPIOA
#define TRIG_PIN1  GPIO_PIN_10
// 우측 초음파 센서 트리거핀
#define TRIG_PORT2 GPIOB
#define TRIG_PIN2  GPIO_PIN_7

void HCSR04_TRG1();
void HCSR04_TRG2();
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim);
void ultrasonic_measure();

#endif /* INC_ULTRASONIC_H_ */
