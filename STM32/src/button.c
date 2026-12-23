#include "button.h"
#include "config.h"

void button_init(button_t *btn)
{
    GPIO_InitTypeDef g = {0};
    g.Pin = btn->pin;
    g.Mode = GPIO_MODE_INPUT;
    g.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(btn->port, &g);
}

bool button_update(button_t *btn, uint32_t now_ms)
{
    bool raw = HAL_GPIO_ReadPin(btn->port, btn->pin) == GPIO_PIN_RESET;

    if (raw != btn->raw)
    {
        btn->raw = raw;
        btn->change_ms = now_ms;
    }
    if (raw != btn->pressed && now_ms - btn->change_ms >= BTN_DEBOUNCE_MS)
    {
        btn->pressed = raw;
        return true;
    }
    return false;
}
