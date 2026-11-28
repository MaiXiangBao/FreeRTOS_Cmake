#include "common_inc.h"
/* Thread Definitions -----------------------------------------------------*/

osThreadId_t Task1Handle;
void Task1(void *argument)
{
    uint32_t count_task1 = 0;
    for (;;)
    {
      taskENTER_CRITICAL();
      printf("Task1 count: %ld\r\n", ++count_task1);
      taskEXIT_CRITICAL();
      delay_ms(10);
     
             
    }
}

osThreadId_t Task2Handle;
void task2(void *argument)
{
    uint32_t count_task2 = 0;
    for (;;)
    {

      taskENTER_CRITICAL();
      printf("Task2 count: %ld\r\n", ++count_task2);
      taskEXIT_CRITICAL();
      delay_ms(10);
     
             
    }
 
}


/* Default Entry -------------------------------------------------------*/
void Main(void)
{
   const osThreadAttr_t Task1_attributes = {
        .name = "Task1",
        .stack_size = 128 * 4,
        .priority = (osPriority_t) osPriorityNormal1,
    };
    Task1Handle = osThreadNew(Task1, NULL, &Task1_attributes);

    const osThreadAttr_t Task2_attributes = {
        .name = "Task2",
        .stack_size = 128 * 4,
        .priority = (osPriority_t) osPriorityNormal2,
    };
    Task2Handle = osThreadNew(task2, NULL, &Task2_attributes);
 
}
        
