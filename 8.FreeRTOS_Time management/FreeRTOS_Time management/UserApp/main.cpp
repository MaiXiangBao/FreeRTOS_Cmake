#include "common_inc.h"
/* Thread Definitions -----------------------------------------------------*/


/*相对延时*/
osThreadId_t Task1Handle;
void Task1(void *argument)
{
    
    for (;;)
    {
       LED0_TOGGLE();
       delay_ms(300);
       vTaskDelay(500);
             
    }
}

/*绝对延时*/
osThreadId_t Task2Handle;

void task2(void *argument)
{

    TickType_t last_wake_time = xTaskGetTickCount();
    for (;;)
    {
       LED1_TOGGLE();
       delay_ms(100);
       vTaskDelayUntil(&last_wake_time, 500);
    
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
        .stack_size = 600,
        .priority = (osPriority_t) osPriorityNormal2,
    };
    Task2Handle = osThreadNew(task2, NULL, &Task2_attributes);
 
}
        
