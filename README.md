# ESP32 Embedded C Fundamentals

A collection of lightweight, independent C programs built from scratch to master low-level embedded software engineering on the ESP32 platform. This repository focuses on bare-metal hardware control, peripheral driver development, and timing management without relying on high-level abstraction wrappers like Arduino.

## Project Objectives
*   Master register-level manipulation and low-level peripheral configuration.
*   Implement industrial communication protocols from scratch.
*   Understand hardware-to-software event handling via interrupts and timers.
*   Develop modular, reusable hardware device drivers in C.

---

## 📂 Repository Structure

The codebase is organized into isolated, self-contained modules progressing from basic I/O to integrated subsystem projects:

*   **`01_gpio_output_led/`** – Digital outputs, current sourcing/sinking, and basic bit-toggling.
*   **`02_gpio_input_ir_sensor/`** – Reading active-high/active-low digital sensor states.
*   **`03_adc_lm35_temperature/`** – Analog-to-Digital conversion, sampling, voltage-to-temperature math.
*   **`04_lcd16x2_driver/`** – Hitach HD44780 parallel bus execution (4-bit/8-bit mode) and character rendering.
*   **`05_project_temp_monitor/`** – Integrated application combining ADC, logic control, and the LCD driver.
*   **`06_uart_serial_terminal/`** – Serial bus configurations, custom print utilities, and packet parsing.
*   **`07_i2c_sensor_bus/`** – Master-slave communications, addressing, and reading sensor registers.
*   **`08_spi_display_driver/`** – High-speed serial stream implementation for graphical modules.
*   **`09_timer_counter/`** – Hardware timer configuration, clock prescalers, and accurate period matching.
*   **`10_pwm_servo_led/`** – Pulse Width Modulation for hardware fading and duty-cycle servo steering.
*   **`11_hardware_interrupts/`** – Edge-triggered Interrupt Service Routines (ISRs) and software debouncing.

---

## 🛠️ Hardware & Tools

### Components Used
*   **Microcontroller:** ESP32 Development Board (e.g., ESP32-WROOM-32)
*   **Sensors:** LM35 (Analog Temp), IR Obstacle Sensor (Digital Input)
*   **Actuators/Outputs:** 10mm LEDs, Servo Motor (e.g., SG90)
*   **Displays:** 16x2 Character LCD, SPI Display Module

### Software Toolchain
*   **Framework:** Espressif ESP-IDF (Official C Framework)
*   **Build System:** CMake / Ninja
*   **Compiler:** `xtensa-esp32-elf-gcc`

---

## How to Build and Flash

Ensure your ESP-IDF environment is configured correctly, then run the following commands from the root of any specific module directory:

1. **Set Target Microcontroller:**
   ```bash
   idf.py set-target esp32
   ```

2. **Configure (Optional):**
   ```bash
   idf.py menuconfig
   ```

3. **Build, Flash, and Monitor:**
   ```bash
   idf.py build flash monitor
   ```
*(Press `Ctrl + ]` to exit the serial monitor).*
