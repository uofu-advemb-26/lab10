#include "pico/low_power.h"
#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"

int main(void) {
  hard_assert(cyw43_arch_init() == PICO_OK);
  while (true) {
    cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 1);
    sleep_ms(10000);
    cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 0);
    if (low_power_sleep_for_ms(10000, NULL, true) != PICO_OK) {
      while (true) tight_loop_contents();
    }
  }
}
