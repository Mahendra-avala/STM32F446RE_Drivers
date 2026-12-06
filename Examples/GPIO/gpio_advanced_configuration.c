#include <stdint.h>
#include "stm32f446xx_gpio_driver.h"

int main(void)
{
    GPIO_PinConfig_t GPIO_LED;

    GPIO_PerClockControl(GPIOA, ENABLE);

    /* Initial configuration: PA5 as push-pull output */
    GPIO_LED.pGPIOx = GPIOA;
    GPIO_LED.GPIO_PinNumber = GPIO_PIN_NO_5;
    GPIO_LED.GPIO_PinMode = GPIO_MODE_OUTPUT;
    GPIO_LED.GPIO_PinSpeed = GPIO_SPEED_LOW;
    GPIO_LED.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    GPIO_LED.GPIO_PinPuPdControl = GPIO_NO_PUPD;
    GPIO_LED.GPIO_PinAltFunMode = 0U;

    GPIO_Init(&GPIO_LED);

    /* Demonstrate output speed configuration */
    GPIO_LED.GPIO_PinSpeed = GPIO_SPEED_MEDIUM;
    GPIO_Init(&GPIO_LED);

    GPIO_LED.GPIO_PinSpeed = GPIO_SPEED_FAST;
    GPIO_Init(&GPIO_LED);

    GPIO_LED.GPIO_PinSpeed = GPIO_SPEED_HIGH;
    GPIO_Init(&GPIO_LED);

    /* Demonstrate open-drain configuration */
    GPIO_LED.GPIO_PinOPType = GPIO_OP_TYPE_OD;
    GPIO_LED.GPIO_PinPuPdControl = GPIO_PIN_PU;
    GPIO_Init(&GPIO_LED);

    /* Return to push-pull configuration */
    GPIO_LED.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    GPIO_LED.GPIO_PinPuPdControl = GPIO_NO_PUPD;
    GPIO_Init(&GPIO_LED);

    /* Lock PA5 configuration until the next MCU reset */
    GPIO_LockPin(GPIOA, GPIO_PIN_NO_5);

    while (1)
    {
        GPIO_ToggleOutputPin(GPIOA, GPIO_PIN_NO_5);

        for (volatile uint32_t i = 0; i < 500000U; i++)
        {
            /* Simple software delay */
        }
    }
}
