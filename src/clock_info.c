#include "hardware/structs/clocks.h"
#include "pico/stdlib.h"
#include <stdio.h>

#include "FreeRTOS.h"
#include "task.h"

#include "pico/cyw43_arch.h"
#include "pico/multicore.h"

void main() {
  stdio_init_all();
  printf("WAKE_EN0:  %08lx\n", clocks_hw->wake_en0);
  printf("WAKE_EN1:  %08lx\n", clocks_hw->wake_en1);
  printf("SLEEP_EN0: %08lx\n", clocks_hw->sleep_en0);
  printf("SLEEP_EN1: %08lx\n", clocks_hw->sleep_en1);
  printf("ENABLED0:  %08lx\n", clocks_hw->enabled0);
  printf("ENABLED1:  %08lx\n", clocks_hw->enabled1);
}
