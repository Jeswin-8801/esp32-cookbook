// Provides the hardware driver functions and structs to control the ESP32's
// pins. Used for: gpio_config_t, GPIO_NUM_2, gpio_config(), and
// gpio_set_level().
#include "driver/gpio.h"

// Core FreeRTOS definitions. Required by the ESP-IDF operating system to
// understand basic RTOS data types, scheduling macros, and timing constants
// like portTICK_PERIOD_MS.
#include "freertos/FreeRTOS.h"

// Provides FreeRTOS task management functions.
// Used for: vTaskDelay(), which pauses the current task and yields the CPU to
// other tasks.
#include "freertos/task.h"

// Standard C library for input/output. Used here strictly for printf().
#include <stdio.h>

// GPIO_NUM_2 is an enum value from driver/gpio.h representing physical pin 2.
#define BLINK_GPIO GPIO_NUM_2

// app_main is the default entry point for all ESP-IDF applications.
// Unlike a standard C main(), ESP-IDF actually spawns app_main as a FreeRTOS
// task automatically after the bootloader finishes initializing the hardware.
void app_main(void) {
  printf("Starting ESP32-C3 LED Blink Program...\n");

  // gpio_config_t is a struct from driver/gpio.h used to configure one or more
  // pins at once.
  gpio_config_t io_conf = {
      // .pin_bit_mask takes a 64-bit integer where each bit represents a GPIO
      // pin.
      // 1ULL (unsigned long long 1) is bit-shifted left by the pin number (2).
      // This tells the hardware registry exactly which pin we are targeting.
      .pin_bit_mask = (1ULL << BLINK_GPIO),

      // Sets the physical direction of the pin.
      // GPIO_MODE_OUTPUT allows the ESP32 to push voltage out to the LED.
      .mode = GPIO_MODE_OUTPUT,

      // Disables the internal pull-up resistor.
      // Not needed for a basic output driving an LED; mostly used for inputs
      // like buttons.
      .pull_up_en = GPIO_PULLUP_DISABLE,

      // Disables the internal pull-down resistor.
      .pull_down_en = GPIO_PULLDOWN_DISABLE,

      // Disables hardware interrupts for this pin. We don't want the CPU to be
      // interrupted by voltage changes here, since we are the ones controlling
      // it.
      .intr_type = GPIO_INTR_DISABLE};

  // gpio_config() from driver/gpio.h takes a pointer to our struct and
  // physically writes these settings into the ESP32-C3's hardware registers.
  gpio_config(&io_conf);

  while (1) {
    printf("LED ON\n");

    // gpio_set_level() from driver/gpio.h changes the pin's voltage.
    // 1 sets the pin HIGH (typically 3.3V on an ESP32).
    gpio_set_level(BLINK_GPIO, 1);

    // vTaskDelay() from freertos/task.h tells the FreeRTOS scheduler to pause
    // this task. Unlike a "dumb" delay loop that hogs the CPU, this lets the
    // ESP32 run Wi-Fi or other tasks in the background. portTICK_PERIOD_MS
    // converts real-world milliseconds into OS "ticks".
    vTaskDelay(1000 / portTICK_PERIOD_MS);

    printf("LED OFF\n");

    // 0 sets the pin LOW (0V / Ground).
    gpio_set_level(BLINK_GPIO, 0);
    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
}
