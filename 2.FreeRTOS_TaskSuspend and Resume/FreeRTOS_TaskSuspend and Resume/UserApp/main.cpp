#include "common_inc.h"
/* Thread Definitions -----------------------------------------------------*/
uint32_t task1_count = 0;
uint32_t task2_count = 0;

osThreadId_t Task1Handle;
void Task1(void *argument)
{
    for (;;)
    {
        printf("Task1 %d\r\n", ++task1_count);       
        LED0_TOGGLE();
        vTaskDelay(500);
    }
}

osThreadId_t Task2Handle;
void Task2(void *argument)
{
    for (;;)
    {
        printf("Task2 %d\r\n", ++task2_count);       
        LED1_TOGGLE();
        vTaskDelay(500);
    }
}

osThreadId_t Task3Handle;
void Task3(void *argument)
{
    uint8_t key_value;
    for (;;)
    {
       
        key_value = key_scan(0);
        if (key_value == KEY0_PRES)
        {
           printf("Task3\r\n");
           osThreadSuspend(Task1Handle); 
        }
        else if (key_value == KEY1_PRES)
        {
           printf("Task3\r\n");
           osThreadResume(Task1Handle); 
        }
        vTaskDelay(10);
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
    Task2Handle = osThreadNew(Task2, NULL, &Task2_attributes);

    const osThreadAttr_t Task3_attributes = {
        .name = "Task3",
        .stack_size = 128 * 4,
        .priority = (osPriority_t) osPriorityNormal3,
    };
    Task3Handle = osThreadNew(Task3, NULL, &Task3_attributes);
}
