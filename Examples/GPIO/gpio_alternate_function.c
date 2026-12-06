#include <stdint.h>
#include "stm32f446xx_gpio_driver.h"

int main(void)
{
    GPIO_PinConfig_t GPIO_TIM3_CH1;

    /* Enable GPIOA peripheral clock */
    GPIO_PerClockControl(GPIOA, ENABLE);

    /* Configure PA6 as TIM3_CH1 */
    GPIO_TIM3_CH1.pGPIOx = GPIOA;
    GPIO_TIM3_CH1.GPIO_PinNumber = GPIO_PIN_NO_6;
    GPIO_TIM3_CH1.GPIO_PinMode = GPIO_MODE_ALTFN;
    GPIO_TIM3_CH1.GPIO_PinSpeed = GPIO_SPEED_HIGH;
    GPIO_TIM3_CH1.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    GPIO_TIM3_CH1.GPIO_PinPuPdControl = GPIO_NO_PUPD;
    GPIO_TIM3_CH1.GPIO_PinAltFunMode = 2U;

    GPIO_Init(&GPIO_TIM3_CH1);

    while (1)
    {
    }
}
