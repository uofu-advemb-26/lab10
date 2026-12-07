# RTOS 10

[Docs here](https://github.com/uofu-embed/rtos/tree/main/labs/10.power)

# Pico pinout

Vbus pin will be connected to power supply at 3.3 volts.
GND is also connected to power supply ground.

# Power modes

FreeRTOS has low power support documentation [here](https://blog.freertos.org/Documentation/02-Kernel/02-Kernel-features/07-Lower-power-support)

# Template instructions

When copying this repo as template, make sure the gitmodules are properly initialized. Use the following command to make sure that git sees the .gitmodules file.

```bash
git submodule add git@github.com:FreeRTOS/FreeRTOS-Kernel.git lib/freertos
git submodule add git@github.com:raspberrypi/pico-sdk.git lib/pico-sdk
git submodule add git@github.com:ThrowTheSwitch/Unity.git lib/unity
```
