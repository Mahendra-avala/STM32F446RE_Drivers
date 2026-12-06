#include <stdint.h>
#include "stm32f446xx_gpio_driver.h"

int main(void)
{
    GPIO_PinConfig_t GPIO_LED;
    GPIO_PinConfig_t GPIO_BUTTON;

    /* Enable GPIO peripheral clocks */
    GPIO_PerClockControl(GPIOA, ENABLE);
    GPIO_PerClockControl(GPIOC, ENABLE);

    /* Configure PA5 as output */
    GPIO_LED.pGPIOx = GPIOA;
    GPIO_LED.GPIO_PinNumber = GPIO_PIN_NO_5;
    GPIO_LED.GPIO_PinMode = GPIO_MODE_OUTPUT;
    GPIO_LED.GPIO_PinSpeed = GPIO_SPEED_LOW;
    GPIO_LED.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    GPIO_LED.GPIO_PinPuPdControl = GPIO_NO_PUPD;
    GPIO_LED.GPIO_PinAltFunMode = 0U;

    GPIO_Init(&GPIO_LED);

    /* Configure PC13 as input */
    GPIO_BUTTON.pGPIOx = GPIOC;
    GPIO_BUTTON.GPIO_PinNumber = GPIO_PIN_NO_13;
    GPIO_BUTTON.GPIO_PinMode = GPIO_MODE_INPUT;
    GPIO_BUTTON.GPIO_PinSpeed = GPIO_SPEED_LOW;
    GPIO_BUTTON.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    GPIO_BUTTON.GPIO_PinPuPdControl = GPIO_PIN_PU;
    GPIO_BUTTON.GPIO_PinAltFunMode = 0U;

    GPIO_Init(&GPIO_BUTTON);

    while (1)
    {
        if (GPIO_ReadFromInputPin(GPIOC, GPIO_PIN_NO_13) == 0U)
        {
            GPIO_SetOutputPin(GPIOA, GPIO_PIN_NO_5);
        }
        else
        {
            GPIO_ResetOutputPin(GPIOA, GPIO_PIN_NO_5);
        }
    }
}
