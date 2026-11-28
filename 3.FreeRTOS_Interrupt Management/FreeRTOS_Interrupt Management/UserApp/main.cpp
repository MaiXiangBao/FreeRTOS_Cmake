#include "common_inc.h"
/* Thread Definitions -----------------------------------------------------*/
uint32_t task1_count = 0;
uint32_t task2_count = 0;

osThreadId_t Task1Handle;
void Task1(void *argument)
{
    uint8_t task1_num = 0;
    for (;;)
    {
    
       if(++task1_num == 5){
        task1_num = 0;
        printf("end disable interrupt\r\n");
        portDISABLE_INTERRUPTS();
        delay_ms(5000);
        printf("start disable interrupt\r\n");
        portENABLE_INTERRUPTS();
       }  
       vTaskDelay(1000);
       
       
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
 
}
