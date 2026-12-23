#ifndef BUTTON_H
#define BUTTON_H

#include "stm32f4xx_hal.h"
#include <stdbool.h>
#include <stdint.h>

/* Button to GND with the internal pull-up */
typedef struct
{
    GPIO_TypeDef *port;
    uint16_t pin;
    bool raw;     /* last reading */
    bool pressed; /* debounced state */
    uint32_t change_ms;
} button_t;

/* The GPIO port clock must already be enabled */
void button_init(button_t *btn);

/* Never waits; returns true when the debounced state has changed */
bool button_update(button_t *btn, uint32_t now_ms);

#endif
