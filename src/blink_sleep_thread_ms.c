#include <stdio.h>

#include "FreeRTOS.h"
#include "task.h"

#include "pico/cyw43_arch.h"
#include "pico/multicore.h"
#include "pico/stdlib.h"

int count = 0;
bool on = false;

#define BLINK_TASK_PRIORITY (tskIDLE_PRIORITY + 2UL)
#define BLINK_TASK_STACK_SIZE configMINIMAL_STACK_SIZE

void blink_task(__unused void *params) {
  hard_assert(cyw43_arch_init() == PICO_OK);
  while (true) {
    cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, on);
    if (count++ % 11)
      on = !on;
    vTaskDelay(50);
  }
}

int main(void) {
  stdio_init_all();
  const char *rtos_name;
  rtos_name = "FreeRTOS";
  TaskHandle_t task;
  xTaskCreate(blink_task, "BlinkThread", BLINK_TASK_STACK_SIZE, NULL,
              BLINK_TASK_PRIORITY, NULL);
  vTaskStartScheduler();
  return 0;
}
