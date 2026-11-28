#include "common_inc.h"
/* Thread Definitions -----------------------------------------------------*/

osTimerId_t timer1_handle;
osTimerId_t timer2_handle;

void timer1_callback(void *argument)
{
   LED0_TOGGLE();
}

void timer2_callback(void *argument)
{
    LED1_TOGGLE();
}

osThreadId_t Task1Handle;
void Task1(void *argument)
{
   
    for (;;)
    {
     
           osDelay(10);
    }
  

       
}


osThreadId_t Task2Handle;
void task2(void *argument)
{
  
    for (;;)
    {
     
     
      osDelay(10); 
    } 
         
}




/* Default Entry -------------------------------------------------------*/
void Main(void)
{

   timer1_handle = osTimerNew(timer1_callback, osTimerPeriodic,0, NULL);
   timer2_handle = osTimerNew(timer2_callback, osTimerOnce, 0, NULL);
   osTimerStart(timer1_handle, 500);
   osTimerStart(timer2_handle, 1000);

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
        
