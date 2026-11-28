#include "common_inc.h"
/* Thread Definitions -----------------------------------------------------*/


#define event_flag1  (1<<0)
#define event_flag2  (1<<1)

osThreadId_t Task1Handle;
void Task1(void *argument)
{
    uint8_t key = 0;
    for (;;)
    {
      key = key_scan(0);
      if(key == KEY0_PRES)
      {
        osThreadFlagsSet(Task2Handle, event_flag1);
      }
      else if(key == KEY1_PRES)
      {
        osThreadFlagsSet(Task3Handle, event_flag2);
      }
         
    }
    osDelay(10);

       
     
}


osThreadId_t Task2Handle;
void task2(void *argument)
{
   uint32_t event = 0;
    for (;;)
    {
      event = osThreadFlagsWait(event_flag1, osFlagsWaitAny,  osWaitForever);
      if(event & event_flag1)
      {
        LED0_TOGGLE();
        printf("KEY0 Pressed\r\n");
      }
     
     
    } 
    osDelay(10);       
}


osThreadId_t Task3Handle;
void task3(void *argument)
{
   uint32_t event = 0;
    for (;;)
    {
      event = osThreadFlagsWait(event_flag2, osFlagsWaitAny,  osWaitForever);
     printf("Event: %d\r\n", event);
      if(event & event_flag2)
      {
        LED1_TOGGLE();
        printf("KEY1 Pressed\r\n");
      
        
      }
     
     
    } 
    osDelay(10);       
}

/* Default Entry -------------------------------------------------------*/
void Main(void)
{

  

   const osThreadAttr_t Task1_attributes = {
        .name = "Task1",
        .stack_size = 1000,
        .priority = (osPriority_t) osPriorityNormal1,
    };
    Task1Handle = osThreadNew(Task1, NULL, &Task1_attributes);

    const osThreadAttr_t Task2_attributes = {
        .name = "Task2",
        .stack_size = 1000,
        .priority = (osPriority_t) osPriorityNormal2,
    };
    Task2Handle = osThreadNew(task2, NULL, &Task2_attributes);

    const osThreadAttr_t Task3_attributes = {
        .name = "Task3",
        .stack_size = 1000,
        .priority = (osPriority_t) osPriorityNormal3,
    };
    Task3Handle = osThreadNew(task3, NULL, &Task3_attributes);

  
}
        
