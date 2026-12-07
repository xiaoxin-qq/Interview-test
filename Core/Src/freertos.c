/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "display_port.h"
#include "lvgl.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */

typedef struct { unsigned key; uint32_t held, timestamp; } KeyEvent;
static osMessageQueueId_t key_queue;
struct button {
    uint16_t pin;
    bool raw, down;
    uint32_t changed, pressed;
};
static struct button keys[] = {{.pin = KEY0_Pin}, {.pin = KEY1_Pin}, {.pin = KEY2_Pin}};

/* USER CODE END Variables */
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for TFTLCD_task */
osThreadId_t TFTLCD_taskHandle;
const osThreadAttr_t TFTLCD_task_attributes = {
  .name = "TFTLCD_task",
  .stack_size = 1024 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for KEY_SCAN_task */
osThreadId_t KEY_SCAN_taskHandle;
const osThreadAttr_t KEY_SCAN_task_attributes = {
  .name = "KEY_SCAN_task",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityLow,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

static void scan_keys(uint32_t now)
{
    for (unsigned i = 0; i < 3; ++i) {
        struct button *k = &keys[i];
        bool pressed = HAL_GPIO_ReadPin(GPIOE, k->pin) == GPIO_PIN_RESET;
        if (pressed != k->raw) {
            k->raw = pressed;
            k->changed = now;
        }
        if (pressed == k->down || now - k->changed < 25) continue;
        k->down = pressed;
        if (pressed) k->pressed = k->changed;
        else {
            KeyEvent event = {i, k->changed - k->pressed, now};
            osMessageQueuePut(key_queue, &event, 0, osWaitForever);
        }
    }
}

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);
void Start_TFTLCD_task(void *argument);
void Start_KEY_SCAN_task(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  key_queue = osMessageQueueNew(16, sizeof(KeyEvent), NULL);
  if (!key_queue) Error_Handler();
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* creation of TFTLCD_task */
  TFTLCD_taskHandle = osThreadNew(Start_TFTLCD_task, NULL, &TFTLCD_task_attributes);

  /* creation of KEY_SCAN_task */
  KEY_SCAN_taskHandle = osThreadNew(Start_KEY_SCAN_task, NULL, &KEY_SCAN_task_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  if (!defaultTaskHandle || !TFTLCD_taskHandle || !KEY_SCAN_taskHandle) {
    Error_Handler();
  }
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN StartDefaultTask */
  /* Infinite loop */
  for(;;)
  {

    osDelay(500);
  }
  /* USER CODE END StartDefaultTask */
}

/* USER CODE BEGIN Header_Start_TFTLCD_task */
/**
* @brief Function implementing the TFTLCD_task thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_Start_TFTLCD_task */
void Start_TFTLCD_task(void *argument)
{
  /* USER CODE BEGIN Start_TFTLCD_task */
  KeyEvent event;
  display_port_init();
  for (;;) {
    while (osMessageQueueGet(key_queue, &event, NULL, 0) == osOK) {
      display_key_release(event.key, event.held, event.timestamp);
    }
    lv_timer_handler();
    osDelay(5);
  }
  /* USER CODE END Start_TFTLCD_task */
}

/* USER CODE BEGIN Header_Start_KEY_SCAN_task */
/**
* @brief Function implementing the KEY_SCAN_task thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_Start_KEY_SCAN_task */
void Start_KEY_SCAN_task(void *argument)
{
  /* USER CODE BEGIN Start_KEY_SCAN_task */
  /* Infinite loop */
  for(;;)
  {
    scan_keys(HAL_GetTick());
    osDelay(10);
  }
  /* USER CODE END Start_KEY_SCAN_task */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

