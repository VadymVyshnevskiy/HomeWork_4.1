#ifndef CONFIG_H
#define CONFIG_H

#include "stm32f4xx_hal.h"

/* On-board KEY button: PA0, to GND when pressed */
#define BTN_PORT GPIOA
#define BTN_PIN GPIO_PIN_0
#define BTN_DEBOUNCE_MS 20U

/* On-board LED: PC13, lights up at the low level */
#define LED_PORT GPIOC
#define LED_PIN GPIO_PIN_13

/* Link to the ESP32: USART2, AF7 */
#define LINK_PORT GPIOA
#define LINK_TX_PIN GPIO_PIN_2 /* -> ESP32 GPIO18 (RX) */
#define LINK_RX_PIN GPIO_PIN_3 /* <- ESP32 GPIO17 (TX) */
#define LINK_TX_TIMEOUT_MS 2U

#endif
