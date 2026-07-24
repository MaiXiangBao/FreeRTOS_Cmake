#ifndef __FREERTOS_H
#define __FREERTOS_H

#ifdef __cplusplus
extern "C" {
#endif

// List of semaphores


// List of Tasks
/*--------------------------------- System Tasks -------------------------------------*/


/*---------------------------------- User Tasks --------------------------------------*/
extern osThreadId_t led0TaskHandle;         // Usage: 512 Bytes stack
extern osThreadId_t led1TaskHandle;         // Usage: 512 Bytes stack
/*---------------- 60K (used) / 64K (for FreeRTOS on ccram) ------------------*/


#ifdef __cplusplus
}
#endif

#endif