#include "common_inc.h"
/* Thread Definitions -----------------------------------------------------*/


char Task1bigMsg[128]={"我是就是肯定会vi说的话vi但是v"};
osMessageQueueId_t  Task1MessageQueue;  /*传递小消息*/
osMessageQueueId_t  Task2MessageQueue;  /*传递大消息*/



osThreadId_t Task1Handle;
void Task1(void *argument)
{
    uint8_t key_msg;
    osStatus err;
    char *msg;
    msg = &Task1bigMsg[0];
    
    for (;;)
    {
        key_msg = key_scan(0);    
        if(key_msg ==  KEY0_PRES || key_msg == KEY1_PRES){
            err = osMessageQueuePut(Task1MessageQueue, &key_msg,0, portMAX_DELAY);
            if(err != osOK)
            {
                printf("Task1 Put Message Failed!!!\r\n");
               
            }
        }     
            
        else if(key_msg == WKUP_PRES)
        {
            err = osMessageQueuePut(Task2MessageQueue, &msg,0, portMAX_DELAY);
            if(err != osOK)
            {
                printf("Task1 Put Message Failed!!!\r\n");
            }
           
        }
            osDelay(10);

      }
       
             
    
}


osThreadId_t Task2Handle;
void task2(void *argument)
{

    osStatus err;
    uint8_t key_msg;
    
    for (;;)
    {
        err = osMessageQueueGet(Task1MessageQueue, &key_msg,0, portMAX_DELAY);
        if(err != osOK)
        {
            printf("Task2 Get Message Failed!!!\r\n");

        }
        else
        {
            printf("Task2 Get Message: %d\r\n", key_msg);
        }
 }
       
    
    
}


osThreadId_t Task3Handle;
void task3(void *argument)
{

    osStatus err;
    char *msg;
    
    for (;;)
    {
        err = osMessageQueueGet(Task2MessageQueue, &msg,0, portMAX_DELAY);
        if(err != osOK)
        {
            printf("Task3 Get Message Failed!!!\r\n");

        }
        else
        {
            printf("Task3 Get Message: %s\r\n", msg);
        }
    
    }
}




/* Default Entry -------------------------------------------------------*/
void Main(void)
{

   Task1MessageQueue = osMessageQueueNew(2,sizeof(uint8_t),NULL);
   if(Task1MessageQueue == NULL)
   {
       printf("Task1MessageQueue New Failed\n");
   }
   Task2MessageQueue = osMessageQueueNew(1,sizeof(char *),NULL);
   if(Task2MessageQueue == NULL)
   {
       printf("Task2MessageQueue New Failed\n");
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
        
