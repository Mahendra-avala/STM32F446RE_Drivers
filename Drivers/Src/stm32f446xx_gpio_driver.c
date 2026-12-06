#include "stm32f446xx_gpio_driver.h"
#include <stddef.h>

/* ---------------------------------------------------------
 * Private helper functions
 * --------------------------------------------------------- */

/*
 * Returns the GPIO port number:
 * GPIOA = 0, GPIOB = 1, ... GPIOH = 7
 *
 * Returns -1 if the pointer is not a valid GPIO port.
 */
static int8_t GPIO_GetPortCode(GPIO_RegDef_t *pGPIOx)
{
    if (pGPIOx == GPIOA) return 0;
    if (pGPIOx == GPIOB) return 1;
    if (pGPIOx == GPIOC) return 2;
    if (pGPIOx == GPIOD) return 3;
    if (pGPIOx == GPIOE) return 4;
    if (pGPIOx == GPIOF) return 5;
    if (pGPIOx == GPIOG) return 6;
    if (pGPIOx == GPIOH) return 7;

    return -1;
}


/* ---------------------------------------------------------
 * 1. Peripheral Clock Control
 * --------------------------------------------------------- */

void GPIO_PerClockControl(GPIO_RegDef_t *pGPIOx, uint8_t EnorDi)
{
    int8_t portCode = GPIO_GetPortCode(pGPIOx);

    if (portCode < 0)
        return;

    if ((EnorDi != ENABLE) && (EnorDi != DISABLE))
        return;

    if (EnorDi == ENABLE)
    {
        RCC->AHB1ENR |= (1U << portCode);
        (void)RCC->AHB1ENR;
    }
    else
    {
        RCC->AHB1ENR &= ~(1U << portCode);
    }
}


/* ---------------------------------------------------------
 * 2. GPIO Initialization
 * --------------------------------------------------------- */

void GPIO_Init(const GPIO_PinConfig_t *pGPIOConfig)
{
    uint32_t pin;
    uint32_t position;
    uint32_t temp;

    if (pGPIOConfig == NULL)
        return;

    if (GPIO_GetPortCode(pGPIOConfig->pGPIOx) < 0)
        return;

    if (pGPIOConfig->GPIO_PinNumber > 15U)
        return;

    if (pGPIOConfig->GPIO_PinMode > GPIO_MODE_ANALOG)
        return;

    if (pGPIOConfig->GPIO_PinSpeed > GPIO_SPEED_HIGH)
        return;

    if (pGPIOConfig->GPIO_PinPuPdControl > GPIO_PIN_PD)
        return;

    if (pGPIOConfig->GPIO_PinOPType > GPIO_OP_TYPE_OD)
        return;

    if ((pGPIOConfig->GPIO_PinMode == GPIO_MODE_ALTFN) &&
        (pGPIOConfig->GPIO_PinAltFunMode > 15U))
        return;

    pin = pGPIOConfig->GPIO_PinNumber;
    position = pin * 2U;

    /* 1. Configure GPIO mode: MODER */
    temp = pGPIOConfig->pGPIOx->MODER;
    temp &= ~(3U << position);
    temp |= ((uint32_t)pGPIOConfig->GPIO_PinMode << position);
    pGPIOConfig->pGPIOx->MODER = temp;


    /* 2. Configure output type: OTYPER */
    temp = pGPIOConfig->pGPIOx->OTYPER;
    temp &= ~(1U << pin);
    temp |= ((uint32_t)pGPIOConfig->GPIO_PinOPType << pin);
    pGPIOConfig->pGPIOx->OTYPER = temp;


    /* 3. Configure output speed: OSPEEDR */
    temp = pGPIOConfig->pGPIOx->OSPEEDR;
    temp &= ~(3U << position);
    temp |= ((uint32_t)pGPIOConfig->GPIO_PinSpeed << position);
    pGPIOConfig->pGPIOx->OSPEEDR = temp;


    /* 4. Configure pull-up/pull-down: PUPDR */
    temp = pGPIOConfig->pGPIOx->PUPDR;
    temp &= ~(3U << position);
    temp |= ((uint32_t)pGPIOConfig->GPIO_PinPuPdControl << position);
    pGPIOConfig->pGPIOx->PUPDR = temp;


    /* 5. Configure alternate function: AFRL or AFRH */
    if (pGPIOConfig->GPIO_PinMode == GPIO_MODE_ALTFN)
    {
        uint32_t afrIndex = pin / 8U;
        uint32_t afrPosition = (pin % 8U) * 4U;

        temp = pGPIOConfig->pGPIOx->AFR[afrIndex];

        temp &= ~(0xFU << afrPosition);

        temp |= ((uint32_t)pGPIOConfig->GPIO_PinAltFunMode
                 << afrPosition);

        pGPIOConfig->pGPIOx->AFR[afrIndex] = temp;
    }
}


/* ---------------------------------------------------------
 * 3. GPIO Deinitialization
 * --------------------------------------------------------- */

void GPIO_DeInit(GPIO_RegDef_t *pGPIOx)
{
    int8_t portCode = GPIO_GetPortCode(pGPIOx);

    if (portCode < 0)
        return;

    /* Set the corresponding GPIO reset bit. */
    RCC->AHB1RSTR |= (1U << portCode);

    /* Clear it to release the peripheral from reset. */
    RCC->AHB1RSTR &= ~(1U << portCode);
}


/* ---------------------------------------------------------
 * 4. Read From Input Pin
 * --------------------------------------------------------- */

uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx,
                              uint8_t PinNumber)
{
    if ((GPIO_GetPortCode(pGPIOx) < 0) || (PinNumber > 15U))
        return 0U;

    return (uint8_t)((pGPIOx->IDR >> PinNumber) & 0x1U);
}


/* ---------------------------------------------------------
 * 5. Read From Input Port
 * --------------------------------------------------------- */

uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx)
{
    if (GPIO_GetPortCode(pGPIOx) < 0)
        return 0U;

    return (uint16_t)(pGPIOx->IDR & 0xFFFFU);
}


/* ---------------------------------------------------------
 * 6. Write To Output Pin
 * --------------------------------------------------------- */

void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx,
                           uint8_t PinNumber,
                           uint8_t Value)
{
    if ((GPIO_GetPortCode(pGPIOx) < 0) ||
        (PinNumber > 15U) ||
        (Value > 1U))
        return;

    if (Value == 1U)
    {
        /* BSRR lower half sets the selected pin. */
        pGPIOx->BSRR = (1U << PinNumber);
    }
    else
    {
        /* BSRR upper half resets the selected pin. */
        pGPIOx->BSRR = (1U << (PinNumber + 16U));
    }
}


/* ---------------------------------------------------------
 * 7. Write To Entire Output Port
 * --------------------------------------------------------- */

void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx,
                            uint16_t Value)
{
    uint32_t setBits;
    uint32_t resetBits;

    if (GPIO_GetPortCode(pGPIOx) < 0)
        return;

    setBits = (uint32_t)Value;
    resetBits = ((uint32_t)(~Value) & 0xFFFFU) << 16U;

    /*
     * Set and reset all 16 output bits in one BSRR write.
     * This does not modify the GPIO configuration registers.
     */
    pGPIOx->BSRR = setBits | resetBits;
}


/* ---------------------------------------------------------
 * 8. Toggle Output Pin
 * --------------------------------------------------------- */

void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx,
                          uint8_t PinNumber)
{
    if ((GPIO_GetPortCode(pGPIOx) < 0) || (PinNumber > 15U))
        return;

    if (pGPIOx->ODR & (1U << PinNumber))
    {
        pGPIOx->BSRR = (1U << (PinNumber + 16U));
    }
    else
    {
        pGPIOx->BSRR = (1U << PinNumber);
    }
}


/* ---------------------------------------------------------
 * 9. Set Output Pin
 * --------------------------------------------------------- */

void GPIO_SetOutputPin(GPIO_RegDef_t *pGPIOx,
                       uint8_t PinNumber)
{
    if ((GPIO_GetPortCode(pGPIOx) < 0) || (PinNumber > 15U))
        return;

    pGPIOx->BSRR = (1U << PinNumber);
}


/* ---------------------------------------------------------
 * 10. Reset Output Pin
 * --------------------------------------------------------- */

void GPIO_ResetOutputPin(GPIO_RegDef_t *pGPIOx,
                         uint8_t PinNumber)
{
    if ((GPIO_GetPortCode(pGPIOx) < 0) || (PinNumber > 15U))
        return;

    pGPIOx->BSRR = (1U << (PinNumber + 16U));
}


/* ---------------------------------------------------------
 * 11. Lock GPIO Pin Configuration
 * --------------------------------------------------------- */

uint8_t GPIO_LockPin(GPIO_RegDef_t *pGPIOx,
                     uint8_t PinNumber)
{
    volatile uint32_t temp;

    if ((GPIO_GetPortCode(pGPIOx) < 0) || (PinNumber > 15U))
        return 0U;

    /*
     * STM32 GPIO lock sequence:
     *
     * 1. Write LCKK = 1 and selected pin bit = 1
     * 2. Write LCKK = 0 and selected pin bit = 1
     * 3. Write LCKK = 1 and selected pin bit = 1
     * 4. Read LCKR
     * 5. Read LCKR again
     */

    uint32_t lockMask = (1U << PinNumber);
    uint32_t lockKey = (1U << 16U);

    pGPIOx->LCKR = lockKey | lockMask;

    pGPIOx->LCKR = lockMask;

    pGPIOx->LCKR = lockKey | lockMask;

    temp = pGPIOx->LCKR;
    temp = pGPIOx->LCKR;

    (void)temp;

    /* Check whether the hardware lock key bit is set. */
    return (uint8_t)((pGPIOx->LCKR >> 16U) & 0x1U);
}
