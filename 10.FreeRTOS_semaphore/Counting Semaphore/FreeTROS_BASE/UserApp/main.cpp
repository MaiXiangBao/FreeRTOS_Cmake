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
        key = key_scan(0);
      

        if(key ==  KEY0_PRES){
            if(Task1Semaphore != NULL){
                err = osSemaphoreRelease(Task1Semaphore);
                if(err != osOK)
                {
                    printf("Task1Semaphore Release Failed!!!\r\n");
                }else{
                    printf("Task1Semaphore Release Success!!!\r\n");
                }

            }
           
        }
        osDelay(10);

       
    }  
}


osThreadId_t Task2Handle;
void task2(void *argument)
{
    osStatus_t err;
    for (;;)
    {
       if(Task1Semaphore != NULL){
           err = osSemaphoreAcquire(Task1Semaphore, osWaitForever);
           if(err == osOK)
           {
               LED1_TOGGLE();
               printf("Task2Semaphore Acquire Success!!!\r\n");
               printf("Task2Semaphore Count: %d\r\n",(int)osSemaphoreGetCount(Task1Semaphore));
         
           }
        osDelay(1000);
       }
    }        
}



/* Default Entry -------------------------------------------------------*/
void Main(void)
{

   Task1Semaphore = osSemaphoreNew(200, 0, NULL);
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

 
}
        
