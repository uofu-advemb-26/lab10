# RTOS 10

[Docs here](https://github.com/uofu-embed/rtos/tree/main/labs/10.power)

# Pico pinout

Vbus pin will be connected to power supply at 3.3 volts.
GND is also connected to power supply ground.

# Current

- sleep_ms: 54mA
- Blink_sleep_thread_ms: 57mA
- busy_loop: 31mA
- dormant: 45mA
- interrupt @ 1KHz: 50mA
- interrupt @ 1MHz: 60mA
- sleep_alarm: 60mA -> 50mA -> 30mA

# Power modes

## Power experiments

The build produces four independent UF2 files under `src/` in the build output:

- `busy_loop.uf2`: continuously executes the arithmetic workload on core 0.
- `interrupt_wfi.uf2`: waits for rising edges on GP10 and toggles the Pico W onboard LED for each recorded edge.
- `sleep_alarm.uf2`: turns the LED on for 10 seconds, then off while sleeping for 10 seconds using a hardware timer alarm. This repeats.
- `dormant_gpio.uf2`: turns the LED on for 10 seconds, then off while dormant until a rising edge on GP10. This repeats.

Flash one UF2 at a time using BOOTSEL, or use `picotool load -f path/to/file.uf2`. The existing `flash` target loads `hello_freertos`, not these experiments. With a Git-based Nix flake, add new files to Git's index before running `nix build`, or use `nix build path:.` to include untracked files.

For the GPIO experiments, connect the generator ground to Pico ground and drive GP10 (physical pin 14) with a 0–3.3 V square wave. Try 1 kHz and 100 kHz, then increase toward 1 MHz. The Pico W LED is on the CYW43 chip, so it is updated outside the interrupt handler; rapid events can coalesce and the LED cannot visibly track these frequencies. GPIO edge interrupts can also be missed when the CPU cannot service them fast enough. Use a scope or logic analyzer on the input and measure supply current for the comparison. The CYW43 initialization and LED contribute to board power, so these are not bare RP2040 power measurements.

The two low-power examples use the `pico_low_power` library supplied by this project's Pico SDK, rather than requiring the older pico-extras `pico_sleep` library. They have the same wake sources as the linked examples but are not exact copies. The alarm example retains the system timer clock and uses a timer alarm; it does not switch to XOSC first. The dormant example switches to XOSC, disables PLLs and other oscillators, configures a GPIO dormant wake, and restores clocks on wake. USB and UART output are disabled in all four experiments. The sleep library can retain clocks needed by linked libraries, including the CYW43 driver, so its power use differs from a minimal sleep setup.

The datasheet's RTC sleep walkthrough uses an RTC alarm and leaves `clk_rtc` running. The linked `hello_sleep_alarm.c` instead calls `sleep_goto_sleep_for`, which keeps the system timer clock running; its setup therefore follows the same sleep pattern with a different alarm and clock mask. Both use deep sleep and WFI. The linked dormant example and library use XOSC, turn off PLLs, configure a GPIO wake event, and restore the clocks after waking, matching the dormant sequence in the datasheet.

FreeRTOS has low power support documentation [here](https://blog.freertos.org/Documentation/02-Kernel/02-Kernel-features/07-Lower-power-support)

# Template instructions

When copying this repo as template, make sure the gitmodules are properly initialized. Use the following command to make sure that git sees the .gitmodules file.

```bash
git submodule add git@github.com:FreeRTOS/FreeRTOS-Kernel.git lib/freertos
git submodule add git@github.com:raspberrypi/pico-sdk.git lib/pico-sdk
git submodule add git@github.com:ThrowTheSwitch/Unity.git lib/unity
```
