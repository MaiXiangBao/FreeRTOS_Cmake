#include "common_inc.h"
/* Thread Definitions -----------------------------------------------------*/
osThreadId_t Task1Handle;
void Task1(void *argument)
{
    for (;;)
    {
        HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_0);
        vTaskDelay(500);
    }
}

osThreadId_t Task2Handle;
void Task2(void *argument)
{
    for (;;)
    {
        HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_1);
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
           //vTaskDelete(Task1Handle);
           osThreadTerminate(Task1Handle); 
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
