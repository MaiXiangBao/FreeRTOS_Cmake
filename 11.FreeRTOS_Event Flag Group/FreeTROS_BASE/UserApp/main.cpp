#include "common_inc.h"
/* Thread Definitions -----------------------------------------------------*/


osEventFlagsId_t event_flag;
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
        osEventFlagsSet(event_flag, event_flag1);
      }
      else if(key == KEY1_PRES)
      {
        osEventFlagsSet(event_flag, event_flag2);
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
      event = osEventFlagsWait(event_flag, event_flag1 | event_flag2, osFlagsWaitAll, osWaitForever);
      if(event & event_flag1)
      {
        LED0_TOGGLE();
        printf("KEY0 Pressed\r\n");
      }
      if(event & event_flag2)
      {
         LED1_TOGGLE();
         printf("KEY1 Pressed\r\n");
      }
      osEventFlagsClear(event_flag, event_flag1 | event_flag2);
    } 
    osDelay(10);       
}




/* Default Entry -------------------------------------------------------*/
void Main(void)
{

   event_flag = osEventFlagsNew(NULL);
   if(event_flag != NULL)
   {
       printf("event_flag Create Success!!!\r\n");
   }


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

  
}
        
