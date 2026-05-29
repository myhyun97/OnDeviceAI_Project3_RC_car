
#include "ultrasonic.h"

uint16_t IC_Value1_1 = 0;       //Echo Pin Rising Check
uint16_t IC_Value1_2 = 0;       //Echo Pin Falling Check
uint16_t echoTime1 = 0;         //Echo Pin High Pulse Time
uint8_t captureFlag1 = 0;
uint16_t distance1 = 0;          // 좌측 초음파 거리 변수

uint16_t IC_Value2_1 = 0;       //Echo Pin Rising Check
uint16_t IC_Value2_2 = 0;       //Echo Pin Falling Check
uint16_t echoTime2 = 0;         //Echo Pin High Pulse Time
uint8_t captureFlag2 = 0;
uint16_t distance2 = 0;          // 우측 초음파 거리 변수

// 초음파 상태 로직
typedef enum{
  US_IDLE,
  US_START,
  US_END
} US_State;

uint8_t us1_state = US_IDLE;    // 좌측 초음파 센서 상태 변수
uint8_t us2_state = US_IDLE;    // 우측 초음파 센서 상태 변수

uint8_t us_state = US_IDLE;     // switch용 초음파 센서 상태 변수
uint32_t prevTime = 0;          // 좌측 초음파 센서 측정 딜레이용 변수
uint32_t prevTime1 = 0;         // 우측 초음파 센서 측정 딜레이용 변수

uint16_t prev_distance1 = 0;    // 차이 기반 필터 변수(좌측)
uint16_t prev_distance2 = 0;    // 차이 기반 필터 변수(우측)

// 차이 기반 필터(거리값 튐 방지)
uint16_t filtered_distance(uint16_t current, uint16_t prev)
{
  int diff = (int)current - (int)prev;
  diff = (diff < 0) ? -diff : diff; // 절대값 구하기(= stdlib.h의 abs)

  if(current < 30) return current;  // 위험거리 즉시 반영(벽과의 거리가 30cm미만으로 떨어지면 현재 속도 대입)
  if(diff >= 30) return prev;       // 점프값 제거(이전 속도와 30cm이상 차이나면 이전 속도 대입)
  return current;
}

void HCSR04_TRG1()
{
  HAL_GPIO_WritePin(TRIG_PORT1, TRIG_PIN1, GPIO_PIN_RESET);
  delay_us(1);
  HAL_GPIO_WritePin(TRIG_PORT1, TRIG_PIN1, GPIO_PIN_SET);
  delay_us(10);
  HAL_GPIO_WritePin(TRIG_PORT1, TRIG_PIN1, GPIO_PIN_RESET);

  __HAL_TIM_ENABLE_IT(&htim2, TIM_IT_CC2);    // 좌측 초음파 센서 tim2_ch2
}

void HCSR04_TRG2()
{
  HAL_GPIO_WritePin(TRIG_PORT2, TRIG_PIN2, GPIO_PIN_RESET);
  delay_us(1);
  HAL_GPIO_WritePin(TRIG_PORT2, TRIG_PIN2, GPIO_PIN_SET);
  delay_us(10);
  HAL_GPIO_WritePin(TRIG_PORT2, TRIG_PIN2, GPIO_PIN_RESET);

  __HAL_TIM_ENABLE_IT(&htim2, TIM_IT_CC3);    // 우측 초음파 센서 tim2_ch3
}

void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
  if(htim->Channel == HAL_TIM_ACTIVE_CHANNEL_2)
  {
    if(captureFlag1 == 0)
    {
      // 초음파를 쏜 시간을 변수1에 저장
      IC_Value1_1 = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_2);
      // 초음파를 받기위해 falling edge로 변경
      __HAL_TIM_SET_CAPTUREPOLARITY(htim, TIM_CHANNEL_2, TIM_INPUTCHANNELPOLARITY_FALLING);
      captureFlag1 = 1;
    }
    else if(captureFlag1 == 1)
    {
      // 초음파를 받은 시간을 변수2에 저장
      IC_Value1_2 = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_2);
      // 타이머 초기화
//      __HAL_TIM_SET_COUNTER(htim, 0);
      // 초음파가 갔다 온 시간 계산
      echoTime1 = (IC_Value1_2 >= IC_Value1_1) ? IC_Value1_2 - IC_Value1_1 : (0xffff - IC_Value1_1) + IC_Value1_2;
      // 시간을 거리로 환산
      distance1 = echoTime1 / 58;
      // 다시 초기 세팅인 rising edge로 변경
      __HAL_TIM_SET_CAPTUREPOLARITY(htim, TIM_CHANNEL_2, TIM_INPUTCHANNELPOLARITY_RISING);
      captureFlag1 = 0;
      us1_state = US_END;   // 초음파 센서1 측정 완료 상태
      __HAL_TIM_DISABLE_IT(htim, TIM_IT_CC2);
    }
  }

  else if(htim->Channel == HAL_TIM_ACTIVE_CHANNEL_3)
  {
    if(captureFlag2 == 0)
    {
      // 초음파를 쏜 시간을 변수1에 저장
      IC_Value2_1 = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_3);
      // 초음파를 받기위해 falling edge로 변경
      __HAL_TIM_SET_CAPTUREPOLARITY(htim, TIM_CHANNEL_3, TIM_INPUTCHANNELPOLARITY_FALLING);
      captureFlag2 = 1;
    }
    else if(captureFlag2 == 1)
    {
      // 초음파를 받은 시간을 변수2에 저장
      IC_Value2_2 = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_3);
      // 타이머 초기화
//      __HAL_TIM_SET_COUNTER(htim, 0);
      // 초음파가 갔다 온 시간 계산
      echoTime2 = (IC_Value2_2 >= IC_Value2_1) ? IC_Value2_2 - IC_Value2_1 : (0xffff - IC_Value2_1) + IC_Value2_2;
      // 시간을 거리로 환산
      distance2 = echoTime2 / 58;
      // 다시 초기 세팅인 rising edge로 변경
      __HAL_TIM_SET_CAPTUREPOLARITY(htim, TIM_CHANNEL_3, TIM_INPUTCHANNELPOLARITY_RISING);
      captureFlag2 = 0;
      us2_state = US_END;   // 초음파 센서2 측정 완료 상태
      __HAL_TIM_DISABLE_IT(htim, TIM_IT_CC3);
    }
  }
}

void ultrasonic_measure()
{
//  // switch로 만든 테스트용 코드
//  if(HAL_GetTick() - prevTime <= 50) return;
//  prevTime = HAL_GetTick();
//
//  switch (us_state) {
//    case US_IDLE:
//      HCSR04_TRG1();
//      us_state = US_START;
//      break;
//    case US_START:
//      HCSR04_TRG2();
//      us_state = US_END;
//      break;
//    case US_END:
//      printf("%d cm %d cm\r\n", distance1, distance2);
//      us_state = US_IDLE;
//      break;
//  }

  // 1. 초음파 센서1 동작
  if(us1_state == US_IDLE && us2_state == US_IDLE)
  {
    HCSR04_TRG1();
    prevTime = HAL_GetTick();
    us1_state = US_START;
  }

  // 초음파 센서1 최대 거리 제한(1m * 2 / 340m/s = 5.8ms, 여유값 포함 10ms로 지정)
  if(us1_state == US_START && us2_state == US_IDLE && HAL_GetTick() - prevTime >= 10)
  {
    distance1 = 99; // 최대값(99cm)

//    __HAL_TIM_SET_COUNTER(&htim2, 0);
    __HAL_TIM_SET_CAPTUREPOLARITY(&htim2, TIM_CHANNEL_2, TIM_INPUTCHANNELPOLARITY_RISING);
    __HAL_TIM_DISABLE_IT(&htim2, TIM_IT_CC2);

    captureFlag1 = 0;
    us1_state = US_END;
  }

  // 2. 초음파 센서2 동작
  if(us1_state == US_END && us2_state == US_IDLE)
  {
    HCSR04_TRG2();
    prevTime1 = HAL_GetTick();
    us2_state = US_START;
  }

  // 초음파 센서2 최대 거리 제한(1m * 2 / 340m/s = 5.8ms, 여유값 포함 10ms로 지정)
  if(us1_state == US_END && us2_state == US_START && HAL_GetTick() - prevTime1 >= 10)
  {
    distance2 = 99; // 최대값(99cm)

//    __HAL_TIM_SET_COUNTER(&htim2, 0);
    __HAL_TIM_SET_CAPTUREPOLARITY(&htim2, TIM_CHANNEL_3, TIM_INPUTCHANNELPOLARITY_RISING);
    __HAL_TIM_DISABLE_IT(&htim2, TIM_IT_CC3);

    captureFlag2 = 0;
    us2_state = US_END;
  }

  // 3. 상태 값 초기화
  if(us1_state == US_END && us2_state == US_END)
  {
    // 차이 기반 필터 적용
//    distance1 = filtered_distance(distance1, prev_distance1);
//    prev_distance1 = distance1;
//    distance2 = filtered_distance(distance2, prev_distance2);
//    prev_distance2 = distance2;

//    printf("%d cm %d cm\r\n", distance1, distance2);    // moserial에서 확인
    us1_state = US_IDLE;
    us2_state = US_IDLE;
  }
}


