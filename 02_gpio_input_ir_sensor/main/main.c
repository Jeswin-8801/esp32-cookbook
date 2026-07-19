#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <stdio.h>

#define LED_GPIO GPIO_NUM_2
#define IR_SENSOR_GPIO GPIO_NUM_3

void app_main(void) {
  printf("Starting IR Sensor LED Alert Program...\n");

  // Configure LED pin as Output
  gpio_config_t led_conf = {.pin_bit_mask = (1ULL << LED_GPIO),
                            .mode = GPIO_MODE_OUTPUT,
                            .pull_up_en = GPIO_PULLUP_DISABLE,
                            .pull_down_en = GPIO_PULLDOWN_DISABLE,
                            .intr_type = GPIO_INTR_DISABLE};
  gpio_config(&led_conf);

  // Configure IR Sensor pin as Input
  gpio_config_t ir_conf = {
      .pin_bit_mask = (1ULL << IR_SENSOR_GPIO),
      .mode = GPIO_MODE_INPUT,
      .pull_up_en = GPIO_PULLUP_ENABLE, // Pull-up ensures stable readings
      .pull_down_en = GPIO_PULLDOWN_DISABLE,
      .intr_type = GPIO_INTR_DISABLE};
  gpio_config(&ir_conf);

  while (1) {
    // Read the IR sensor state. Most modules (like the FC-51) are Active-Low.
    // 0 = Obstacle detected, 1 = Path clear
    int sensor_state = gpio_get_level(IR_SENSOR_GPIO);

    if (sensor_state == 0) {
      printf("Obstacle detected! Blinking...\n");

      // Fast blink cycle
      gpio_set_level(LED_GPIO, 1);
      vTaskDelay(100 / portTICK_PERIOD_MS);
      gpio_set_level(LED_GPIO, 0);
      vTaskDelay(100 / portTICK_PERIOD_MS);
    } else {
      // Ensure LED remains off when no obstacle is present
      gpio_set_level(LED_GPIO, 0);

      // Small delay to prevent the loop from hogging the CPU (Watchdog timeout)
      vTaskDelay(100 / portTICK_PERIOD_MS);
    }
  }
}
