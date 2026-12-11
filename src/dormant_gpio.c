#include "pico/low_power.h"
#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"

#define WAKE_GPIO 10
int main(void) {
  hard_assert(cyw43_arch_init() == PICO_OK);
  gpio_init(WAKE_GPIO);
  gpio_set_dir(WAKE_GPIO, GPIO_IN);
  gpio_pull_down(WAKE_GPIO);
  while (true) {
    cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 1);
    sleep_ms(10000);
    cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 0);
    if (low_power_dormant_until_gpio_pin_state(
            WAKE_GPIO, true, true, DORMANT_CLOCK_SOURCE_XOSC, NULL) != PICO_OK) {
      while (true) tight_loop_contents();
    }
  }
}
