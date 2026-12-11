# This is the main binary. List your C files here.
add_executable(hello_freertos hello_freertos.c)
add_executable(clock_info clock_info.c)
add_executable(blink_sleep_ms blink_sleep_ms.c)
add_executable(blink_sleep_thread_ms blink_sleep_thread_ms.c)

foreach(demo busy_loop interrupt_wfi sleep_alarm dormant_gpio)
  add_executable(${demo} ${demo}.c)
  target_link_libraries(${demo} PRIVATE pico_stdlib)
  pico_enable_stdio_usb(${demo} 0)
  pico_enable_stdio_uart(${demo} 0)
  pico_add_extra_outputs(${demo})
endforeach()
target_link_libraries(sleep_alarm PRIVATE pico_low_power)
target_link_libraries(dormant_gpio PRIVATE pico_low_power)
foreach(demo interrupt_wfi sleep_alarm dormant_gpio)
  target_link_libraries(${demo} PRIVATE pico_cyw43_arch_none)
endforeach()

pico_set_program_name(hello_freertos "test")
pico_set_program_version(hello_freertos "0.1")

# Modify the below lines to enable/disable output over UART/USB. These are
# mutually exclusive, only set one.
pico_enable_stdio_uart(hello_freertos 0)
pico_enable_stdio_usb(hello_freertos 1)

pico_enable_stdio_usb(clock_info 1)

# Add the libraries to the build
target_link_libraries(
  hello_freertos PRIVATE pico_stdlib pico_multicore pico_async_context_freertos
                         FreeRTOS-Kernel-Heap4)

target_link_libraries(
  clock_info PRIVATE pico_stdlib pico_multicore pico_async_context_freertos
                     FreeRTOS-Kernel-Heap4)

target_link_libraries(
  blink_sleep_ms PRIVATE pico_stdlib pico_multicore pico_async_context_freertos
                         FreeRTOS-Kernel-Heap4)

target_link_libraries(
  blink_sleep_thread_ms
  PRIVATE pico_stdlib pico_multicore pico_async_context_freertos
          FreeRTOS-Kernel-Heap4)

# The CYW43 is the Wifi/Bluetooth module. If the board is set to pico_w, this
# variable will be set and the wireless libraries added.
if(PICO_CYW43_SUPPORTED)
  # For led support on pico_w
  target_link_libraries(hello_freertos PRIVATE pico_cyw43_arch_none)
  target_link_libraries(clock_info PRIVATE pico_cyw43_arch_none)
  target_link_libraries(blink_sleep_ms PRIVATE pico_cyw43_arch_none)
  target_link_libraries(blink_sleep_thread_ms PRIVATE pico_cyw43_arch_none)
endif()

# Another pico macro which generates the uf2 file in addition to the elf
pico_add_extra_outputs(hello_freertos)

find_program(OPENOCD openocd)
find_program(PICOTOOL picotool)

add_custom_target(
  flash
  ${PICOTOOL} load -f $<TARGET_FILE:hello_freertos>
  DEPENDS hello_freertos)

add_custom_target(
  openocd_flash
  ${OPENOCD}
  -s
  ${OPENOCD_PATH}
  -f
  interface/cmsis-dap.cfg
  -f
  target/rp2040.cfg
  -c
  'adapter speed 5000; program "$<TARGET_FILE:hello_freertos>" verify reset exit'
  DEPENDS hello_freertos)
