#include <stdint.h>
#include "stm32f446xx_gpio_driver.h"

int main(void)
{
    GPIO_PinConfig_t GPIO_INPUT;
    GPIO_PinConfig_t GPIO_LED;

    GPIO_PerClockControl(GPIOA, ENABLE);

    /* Configure PA0 as input */
    GPIO_INPUT.pGPIOx = GPIOA;
    GPIO_INPUT.GPIO_PinNumber = GPIO_PIN_NO_0;
    GPIO_INPUT.GPIO_PinMode = GPIO_MODE_INPUT;
    GPIO_INPUT.GPIO_PinSpeed = GPIO_SPEED_LOW;
    GPIO_INPUT.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    GPIO_INPUT.GPIO_PinPuPdControl = GPIO_PIN_PU;
    GPIO_INPUT.GPIO_PinAltFunMode = 0U;

    /* Configure PA5 as output */
    GPIO_LED.pGPIOx = GPIOA;
    GPIO_LED.GPIO_PinNumber = GPIO_PIN_NO_5;
    GPIO_LED.GPIO_PinMode = GPIO_MODE_OUTPUT;
    GPIO_LED.GPIO_PinSpeed = GPIO_SPEED_LOW;
    GPIO_LED.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    GPIO_LED.GPIO_PinPuPdControl = GPIO_NO_PUPD;
    GPIO_LED.GPIO_PinAltFunMode = 0U;

    GPIO_Init(&GPIO_INPUT);
    GPIO_Init(&GPIO_LED);

    while (1)
    {
        if (GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0) == 1U)
        {
            GPIO_SetOutputPin(GPIOA, GPIO_PIN_NO_5);
        }
        else
        {
            GPIO_ResetOutputPin(GPIOA, GPIO_PIN_NO_5);
        }
    }
}
