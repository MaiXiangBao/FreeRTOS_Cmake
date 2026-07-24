#include "common_inc.h"
/* Thread Definitions -----------------------------------------------------*/
osThreadId_t led0TaskHandle;
void led0Task(void *argument)
{
    for (;;)
    {
        HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_0);
        osDelay(500);
    }
}

osThreadId_t led1TaskHandle;
void led1Task(void *argument)
{
    for (;;)
    {
        HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_1);
        osDelay(200);
    }
}

/* Default Entry -------------------------------------------------------*/
void Main(void)
{
   const osThreadAttr_t ledTask_attributes = {
        .name = "ledTask",
        .stack_size = 128 * 4,
        .priority = (osPriority_t) osPriorityNormal,
    };
    led0TaskHandle = osThreadNew(led0Task, NULL, &ledTask_attributes);

    const osThreadAttr_t led1Task_attributes = {
        .name = "led1Task",
        .stack_size = 128 * 4,
        .priority = (osPriority_t) osPriorityNormal,
    };
    led1TaskHandle = osThreadNew(led1Task, NULL, &led1Task_attributes);

}
