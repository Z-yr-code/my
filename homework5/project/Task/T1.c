#include "T1.h"
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

extern osThreadId_t T1Handle;
extern TIM_HandleTypeDef htim1;
extern ADC_HandleTypeDef hadc1;
extern UART_HandleTypeDef huart1;
extern uint32_t CRC08_Verify(uint8_t *Data, uint32_t Lenth /* With check code lenth 1 */);
extern uint8_t CRC08_Calculate(uint8_t *Data, uint32_t Lenth /* Without check code lenth 1 */);
uint16_t adc=0;
uint16_t angledata=1500;
uint16_t anglechuankou=90;
volatile uint16_t state=0;
uint8_t data[3];
volatile uint16_t angle;
uint32_t length=3;
void duoji(void *argument){
  while(1){
	 if(state==1){
	 angledata=500+(adc*2000)/4095;
	 __HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,angledata);
	}
	 else if(state==2){
		 anglechuankou=500+(angle*2000)/180;
		 __HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,anglechuankou);
	 }
	 else if(state==0){
	 __HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,angledata);
	}	vTaskDelay(20);
	}
}
void datainput(void *argument){
	while(1){
   if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_1)==GPIO_PIN_RESET){
	 vTaskDelay(20);
	 if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_1)==GPIO_PIN_RESET){
	 state++;}
	 }
	 if(state==3){state=0;}
	 HAL_ADC_Start(&hadc1);
	 if(HAL_ADC_PollForConversion(&hadc1,1000)==HAL_OK){
	 adc=HAL_ADC_GetValue(&hadc1);
	 }
	 HAL_ADC_Stop(&hadc1);
	 vTaskDelay(20);
 }
}
void LED(void *argument){
  while(1){
	 if(state==0){
	 HAL_GPIO_TogglePin(GPIOC,GPIO_PIN_13);
	 vTaskDelay(500);}
	 else if(state==1){
	 HAL_GPIO_WritePin(GPIOC,GPIO_PIN_13,GPIO_PIN_RESET);
	 vTaskDelay(20);}
	 else if(state==2){
	 HAL_GPIO_TogglePin(GPIOC,GPIO_PIN_13);
	 vTaskDelay(100);}
	}
}
void usart(void *argument){
  while(1){
	 if(HAL_UART_Receive(&huart1,data,3,100)==HAL_OK){
	  if(data[0]==0xA5){
	   if(CRC08_Verify(data,length)==1){
		 angle=data[1];
	   HAL_UART_Transmit(&huart1,&data[1],1,100);}
		 else{
		 data[2]=CRC08_Calculate(data,length-1);
		 HAL_UART_Transmit(&huart1,&data[2],1,100);}
	 }      
	  }
   vTaskDelay(20);}
}