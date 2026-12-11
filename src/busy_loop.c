#pragma GCC optimize ("O0")

#include <stdint.h>

int main(void) {
  volatile uint32_t k;
  while (1) {
    for (int i = 0; i < 30; ++i) {
      uint32_t j = 0;
      j = ((~j >> i) + 1u) * 27644437u;
      k = j;
    }
  }
}
