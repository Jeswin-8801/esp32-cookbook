# ESP32-C3 LED Blink Project

This is a simple ESP-IDF project that blinks an LED connected to **GPIO 2** of an ESP32-C3 microcontroller. The LED turns on for 1 second and then turns off for 1 second in an infinite loop.

## 🛠 Hardware Requirements

To build this circuit, you will need:
*   1x ESP32-C3 Development Board
*   1x LED (Any color, e.g., 5mm Red or Blue)
*   1x Resistor (220Ω to 330Ω recommended)
*   1x Breadboard
*   2x Jumper wires

## 🔌 Wiring Guide

The ESP32-C3 operates on 3.3V logic. You must wire the LED in series with a resistor to complete the circuit back to the ESP32's Ground (GND) pin. 

| ESP32-C3 Pin | Component Connection | Description |
| :--- | :--- | :--- |
| **GPIO 2** | Resistor (Either end) | The code sets this pin `HIGH` (3.3V) to turn the LED on. |
| **-** | LED **Anode** (Long Leg / +) | Connect the other end of the resistor to the LED's longer leg. |
| **GND** | LED **Cathode** (Short Leg / -) | Connect the shorter leg of the LED directly to the ESP32's GND pin. |

## 📐 Circuit Diagram

```text
       ESP32-C3
      ┌────────┐
      │        │
      │ GPIO 2 ├───────────[ 220Ω Resistor ]──────────┐
      │        │                                      │
      │        │                                    + │ (Anode / Long Leg)
      │        │                                     ▼▼  LED
      │        │                                    - │ (Cathode / Short Leg)
      │  GND   ├──────────────────────────────────────┘
      │        │
      └────────┘

```
