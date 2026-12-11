#include "pico/stdlib.h"
#include <stdio.h>

#include "FreeRTOS.h"
#include "task.h"

#include "pico/cyw43_arch.h"
#include "pico/multicore.h"

int count = 0;
bool on = false;

void main() {
  hard_assert(cyw43_arch_init() == PICO_OK);
  while (true) {
    cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, on);
    if (count++ % 11)
      on = !on;
    sleep_ms(50);
  }
}
