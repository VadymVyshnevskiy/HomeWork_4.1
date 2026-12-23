#include "button.h"
#include "config.h"
#include "error_handler.h"
#include "link.h"
#include "protocol.h"

static button_t button = {.port = BTN_PORT, .pin = BTN_PIN};

static void gpio_init(void)
{
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();

    button_init(&button);

    HAL_GPIO_WritePin(LED_PORT, LED_PIN, GPIO_PIN_SET); /* LED off */

    GPIO_InitTypeDef g = {0};
    g.Pin = LED_PIN;
    g.Mode = GPIO_MODE_OUTPUT_PP;
    g.Pull = GPIO_NOPULL;
    g.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(LED_PORT, &g);
}

int main(void)
{
    HAL_Init();
    gpio_init();
    link_init();

    while (1)
    {
        if (button_update(&button, HAL_GetTick()) && button.pressed)
        {
            link_send(CMD_TOGGLE_LED);
        }

        uint8_t byte;
        if (link_receive(&byte) && byte == CMD_TOGGLE_LED)
        {
            HAL_GPIO_TogglePin(LED_PORT, LED_PIN);
        }
    }
}

void SysTick_Handler(void)
{
    HAL_IncTick();
}

void Error_Handler(void)
{
    __disable_irq();
    while (1)
    {
    }
}
