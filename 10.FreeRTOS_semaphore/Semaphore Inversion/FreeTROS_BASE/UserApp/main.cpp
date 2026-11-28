#include "common_inc.h"
/* Thread Definitions -----------------------------------------------------*/


osSemaphoreId_t Task1Semaphore;

osThreadId_t Task1Handle;
void Task1(void *argument)
{
    uint8_t key;
    osStatus_t err;
    for (;;)
    {
        printf("low_task Get Semaphore Success!!!\\r\n");
        osSemaphoreRelease(Task1Semaphore);
        printf("low_task is running!!!\\r\n");
        delay_ms(3000);
        printf("low_task Release Semaphore Success!!!\\r\n");
        osSemaphoreAcquire(Task1Semaphore,portMAX_DELAY); 
        vTaskDelay(1000);
     
    }
        osDelay(10);

       
     
}


osThreadId_t Task2Handle;
void task2(void *argument)
{
   
    for (;;)
    {
       printf("middle_task is running!!!\\r\n");
       vTaskDelay(1000);
    }        
}


osThreadId_t Task3Handle;
void task3(void *argument)
{
   
    for (;;)
    {
       printf("high_task Get Semaphore Success!!!\\r\n");
        osSemaphoreRelease(Task1Semaphore);
        printf("high_task is running!!!\\r\n");
        delay_ms(1000);
        printf("high_task Release Semaphore Success!!!\\r\n");
        osSemaphoreAcquire(Task1Semaphore,portMAX_DELAY); 
        vTaskDelay(1000);
    }        
}


/* Default Entry -------------------------------------------------------*/
void Main(void)
{

   Task1Semaphore = osSemaphoreNew(1, 0, NULL);
   if(Task1Semaphore != NULL)
   {
       printf("Task1Semaphore Create Success!!!\r\n");
   }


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

    const osThreadAttr_t Task3_attributes = {
        .name = "Task3",
        .stack_size = 128 * 4,
        .priority = (osPriority_t) osPriorityNormal3,
    };
    Task3Handle = osThreadNew(task3, NULL, &Task3_attributes);
 
}
        
