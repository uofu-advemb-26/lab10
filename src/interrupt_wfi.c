#include "hardware/sync.h"
#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"

#define INPUT_GPIO 10
static volatile uint32_t edge_count;

static void gpio_callback(uint gpio, uint32_t events) {
  if (gpio == INPUT_GPIO && (events & GPIO_IRQ_EDGE_RISE)) {
    ++edge_count;
  }
}

int main(void) {
  hard_assert(cyw43_arch_init() == PICO_OK);
  gpio_init(INPUT_GPIO);
  gpio_set_dir(INPUT_GPIO, GPIO_IN);
  gpio_pull_down(INPUT_GPIO);
  gpio_set_irq_enabled_with_callback(INPUT_GPIO, GPIO_IRQ_EDGE_RISE, true,
                                     gpio_callback);
  uint32_t handled = 0;
  while (true) {
    uint32_t state = save_and_disable_interrupts();
    if (handled == edge_count) {
      __wfi();
    }
    uint32_t current = edge_count;
    restore_interrupts(state);
    if (current != handled) {
      cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, current & 1u);
      handled = current;
    }
  }
}
