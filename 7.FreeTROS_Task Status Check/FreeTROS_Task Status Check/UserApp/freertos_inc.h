#ifndef __FREERTOS_H
#define __FREERTOS_H

#ifdef __cplusplus
extern "C" {
#endif

// List of semaphores


// List of Tasks
/*--------------------------------- System Tasks -------------------------------------*/


/*---------------------------------- User Tasks --------------------------------------*/
extern osThreadId_t Task1Handle;         // Usage: 512 Bytes stack
extern osThreadId_t Task2Handle;         // Usage: 512 Bytes stack
extern osThreadId_t Task3Handle;         // Usage: 512 Bytes stack
/*---------------- 60K (used) / 64K (for FreeRTOS on ccram) ------------------*/


#ifdef __cplusplus
}
#endif

#endif