#include "link.h"
#include "config.h"
#include "error_handler.h"
#include "protocol.h"

static UART_HandleTypeDef huart2;

void link_init(void)
{
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_USART2_CLK_ENABLE();

    GPIO_InitTypeDef g = {0};
    g.Pin = LINK_TX_PIN | LINK_RX_PIN;
    g.Mode = GPIO_MODE_AF_PP;
    g.Pull = GPIO_PULLUP; /* RX stays idle while the ESP32 is disconnected */
    g.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    g.Alternate = GPIO_AF7_USART2;
    HAL_GPIO_Init(LINK_PORT, &g);

    huart2.Instance = USART2;
    huart2.Init.BaudRate = LINK_BAUDRATE;
    huart2.Init.WordLength = UART_WORDLENGTH_8B;
    huart2.Init.StopBits = UART_STOPBITS_1;
    huart2.Init.Parity = UART_PARITY_NONE;
    huart2.Init.Mode = UART_MODE_TX_RX;
    huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart2.Init.OverSampling = UART_OVERSAMPLING_16;
    if (HAL_UART_Init(&huart2) != HAL_OK)
    {
        Error_Handler();
    }
}

void link_send(uint8_t byte)
{
    HAL_UART_Transmit(&huart2, &byte, 1, LINK_TX_TIMEOUT_MS); /* ~0.1 ms at 115200 */
}

bool link_receive(uint8_t *byte)
{
    uint32_t status = USART2->SR;

    if ((status & (USART_SR_RXNE | USART_SR_ORE)) == 0U)
    {
        return false;
    }
    *byte = (uint8_t)USART2->DR; /* reading SR, then DR also clears the error flags */

    return (status & (USART_SR_FE | USART_SR_NE)) == 0U; /* drop damaged bytes */
}
