
#include "mode.h"

extern uint8_t rxData[1];
extern uint8_t rxSave;

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  if(huart->Instance == USART6)
  {
    // manual() 동작
    if(rxData[0] == 'A')
    {
      rxData[0] = '\0';
      rxSave = 1;
    }
    // auto() 동작
    if(rxData[0] == 'C')
    {
      rxData[0] = '\0';
      rxSave = 2;
    }

//    HAL_UART_Transmit(&huart2, rxData, sizeof(rxData), 0xffff);   // moserial로 전송
//    HAL_UART_Receive_IT(&huart2, rxData, sizeof(rxData));
    HAL_UART_Receive_IT(&huart6, rxData, sizeof(rxData));
  }
}

void manual_mode()
{
  if(rxData[0] == 'E')  // 전진
  {
    rxData[0] = '\0';
    TIM3->CCR1 = 400;   // 좌측 속도 제어
    TIM3->CCR2 = 400;   // 우측 속도 제어
    forward();
  }

  if(rxData[0] == 'K')  // 후진
  {
    rxData[0] = '\0';
    TIM3->CCR1 = 400;   // 좌측 속도 제어
    TIM3->CCR2 = 400;   // 우측 속도 제어
    backward();
  }

  if(rxData[0] == 'H')  // 정지
  {
    rxData[0] = '\0';
    TIM3->CCR1 = 400;   // 좌측 속도 제어
    TIM3->CCR2 = 400;   // 우측 속도 제어
    stop();
  }

  if(rxData[0] == 'D')  // 좌전진
  {
    rxData[0] = '\0';
    TIM3->CCR1 = 200;   // 좌측 속도 제어
    TIM3->CCR2 = 800;   // 우측 속도 제어
    forward();
  }

  if(rxData[0] == 'F')  // 우전진
  {
    rxData[0] = '\0';
    TIM3->CCR1 = 800;   // 좌측 속도 제어
    TIM3->CCR2 = 200;   // 우측 속도 제어
    forward();
  }

  if(rxData[0] == 'J')  // 좌후진
  {
    rxData[0] = '\0';
    TIM3->CCR1 = 200;   // 좌측 속도 제어
    TIM3->CCR2 = 800;   // 우측 속도 제어
    backward();
  }

  if(rxData[0] == 'L')  // 우후진
  {
    rxData[0] = '\0';
    TIM3->CCR1 = 800;   // 좌측 속도 제어
    TIM3->CCR2 = 200;   // 우측 속도 제어
    backward();
  }
}

extern uint16_t distance1;
extern uint16_t distance2;
int error;

void auto_mode()
{
//  error = distance1 - distance2;

  if(distance1 > distance2)
  {
    if(distance1 > 20)
    {
      if(distance1 > 30)
      {
        TIM3->CCR1 = 0;     // 좌측 속도 제어
        TIM3->CCR2 = 900;   // 우측 속도 제어
        forward();
        return;
      }
      TIM3->CCR1 = 000;   // 좌측 속도 제어
      TIM3->CCR2 = 000;   // 우측 속도 제어
      stop();
      return;
    }
    TIM3->CCR1 = 100;   // 좌측 속도 제어
    TIM3->CCR2 = 300;   // 우측 속도 제어
    forward();
    return;
  }
  if(distance2 > distance1)
  {
    if(distance2 > 20)
    {
      if(distance2 > 30)
      {
        TIM3->CCR1 = 900;   // 좌측 속도 제어
        TIM3->CCR2 = 0;     // 우측 속도 제어
        forward();
        return;
      }
      TIM3->CCR1 = 000;   // 좌측 속도 제어
      TIM3->CCR2 = 000;   // 우측 속도 제어
      stop();
      return;
    }
    TIM3->CCR1 = 300;   // 좌측 속도 제어
    TIM3->CCR2 = 100;   // 우측 속도 제어
    forward();
    return;
  }
}


