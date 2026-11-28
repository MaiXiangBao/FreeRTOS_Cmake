#ifndef REF_RTOS_COMMON_INC_H
#define REF_RTOS_COMMON_INC_H

#define CONFIG_FW_VERSION 1.0

/*---------------------------- C Scope ---------------------------*/
#ifdef __cplusplus
extern "C" {
#endif


#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "freertos_inc.h" 
#include "string.h"
#include "gpio.h"
#include "key.h"
#include "usart.h"
#include "exti.h"
#include "led.h"
#include "delay.h"
void Main(void);




#ifdef __cplusplus
}

/*---------------------------- C++ Scope ---------------------------*/


#endif
#endif //REF_STM32F4_COMMON_INC_H
