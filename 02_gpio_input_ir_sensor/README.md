# 02. IR Sensor LED Alert

This project demonstrates how to read a digital input signal and trigger a hardware output using the ESP32-C3. The system continuously monitors an Infrared (IR) obstacle avoidance sensor. When an object breaks the IR beam, the code triggers a fast-blinking alert sequence on an external LED.

## 🛠 Components Used

*   1x ESP32-C3 Development Board
*   1x IR Obstacle Avoidance Sensor (e.g., FC-51)
*   1x LED (Any color)
*   1x Resistor (220Ω - 330Ω)
*   1x Breadboard
*   Jumper wires

## 🔌 Wiring Guide

**⚠️ CRITICAL:** Always power the IR sensor from the **3.3V** pin, not the 5V pin. Sending a 5V signal back to the ESP32-C3's GPIO input can permanently damage the pin.

| ESP32-C3 Pin | Component | Connection | Description |
| :--- | :--- | :--- | :--- |
| **3.3V** | IR Sensor | `VCC` | Provides safe logic-level power to the sensor. |
| **GND** | IR Sensor | `GND` | Common ground for the sensor. |
| **GPIO 3** | IR Sensor | `OUT` / `DO` | Reads the digital signal (LOW = object detected). |
| **GPIO 2** | Resistor  | Either end | Outputs 3.3V to turn on the LED. |
| **-** | LED       | **Anode** (+) | Connect the other end of the resistor to the long leg. |
| **GND** | LED       | **Cathode** (-) | Connect the short leg directly to GND. |

## 📐 Circuit Diagram

```text

                               ESP32-C3
                              ┌────────┐
 (GND) ───────────────[ GND  ]┤        ├[ GPIO 2 ]───────────[ 220Ω Resistor ]──────────┐
        │                     │        │                                                │
        │  (VCC) ──┬──[ 3.3V ]┤        ├[ GPIO 3 ]──────┐                             + │ (Anode)
        │          │          │        │                │                              ▼▼  LED
        │          │          └────────┘                │                             - │ (Cathode)
        │          │                                    │                               │
        │          │    FC-51 IR Sensor                 │                               │
        │          │      ┌─────────┐                   │                               │
        │          └──────┤ VCC     │                   │                               │
        │                 │         │                   │                               │
        │                 │ OUT/DO  ├───────────────────┘                               │
        │                 │         │                                                   │
        ├─────────────────┤ GND     │                                                   │
        │                 └─────────┘                                                   │
        │                                                                               │
        └───────────────────────────────────────────────────────────────────────────────┘

```
