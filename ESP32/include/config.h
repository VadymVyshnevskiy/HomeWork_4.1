#pragma once

#include <Arduino.h>

constexpr uint8_t BUTTON_PIN = 7; // to GND when pressed
constexpr uint8_t LED_PIN = 15;   // -> 220 Ohm -> LED -> GND

constexpr uint8_t LINK_TX_PIN = 17; // -> STM32 PA3 (RX)
constexpr uint8_t LINK_RX_PIN = 18; // <- STM32 PA2 (TX)

constexpr uint32_t BUTTON_DEBOUNCE_MS = 20;
