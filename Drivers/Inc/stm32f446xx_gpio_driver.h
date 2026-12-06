#ifndef STM32F446XX_GPIO_DRIVER_H
#define STM32F446XX_GPIO_DRIVER_H

#include "stm32f446xx.h"


/************************************************************
 * 1. GPIO PIN NUMBERS
 ************************************************************/

#define GPIO_PIN_NO_0       0U
#define GPIO_PIN_NO_1       1U
#define GPIO_PIN_NO_2       2U
#define GPIO_PIN_NO_3       3U
#define GPIO_PIN_NO_4       4U
#define GPIO_PIN_NO_5       5U
#define GPIO_PIN_NO_6       6U
#define GPIO_PIN_NO_7       7U
#define GPIO_PIN_NO_8       8U
#define GPIO_PIN_NO_9       9U
#define GPIO_PIN_NO_10      10U
#define GPIO_PIN_NO_11      11U
#define GPIO_PIN_NO_12      12U
#define GPIO_PIN_NO_13      13U
#define GPIO_PIN_NO_14      14U
#define GPIO_PIN_NO_15      15U


/************************************************************
 * 2. GPIO PIN MODES
 ************************************************************/

/*
 * MODER register:
 *
 * 00 = Input mode
 * 01 = General purpose output mode
 * 10 = Alternate function mode
 * 11 = Analog mode
 */

#define GPIO_MODE_INPUT         0U
#define GPIO_MODE_OUTPUT        1U
#define GPIO_MODE_ALTFN         2U
#define GPIO_MODE_ANALOG        3U


/************************************************************
 * 3. GPIO OUTPUT TYPES
 ************************************************************/

/*
 * OTYPER register:
 *
 * 0 = Push-pull
 * 1 = Open-drain
 */

#define GPIO_OP_TYPE_PP         0U
#define GPIO_OP_TYPE_OD         1U


/************************************************************
 * 4. GPIO OUTPUT SPEEDS
 ************************************************************/

/*
 * OSPEEDR register:
 *
 * 00 = Low speed
 * 01 = Medium speed
 * 10 = High speed
 * 11 = Very high speed
 */

#define GPIO_SPEED_LOW          0U
#define GPIO_SPEED_MEDIUM       1U
#define GPIO_SPEED_FAST         2U
#define GPIO_SPEED_HIGH         3U


/************************************************************
 * 5. GPIO PULL-UP / PULL-DOWN
 ************************************************************/

/*
 * PUPDR register:
 *
 * 00 = No pull-up, no pull-down
 * 01 = Pull-up
 * 10 = Pull-down
 * 11 = Reserved
 */

#define GPIO_NO_PUPD            0U
#define GPIO_PIN_PU             1U
#define GPIO_PIN_PD             2U


/************************************************************
 * 6. GPIO PIN CONFIGURATION STRUCTURE
 ************************************************************/
/*
 * GPIO_PinConfig_t
 *
 * Holds all configuration parameters required
 * to initialize a single GPIO pin.
 *
 * pGPIOx             : GPIO peripheral (GPIOA to GPIOH)
 * GPIO_PinNumber     : Pin number (0 to 15)
 * GPIO_PinMode       : Input, Output, Alternate Function, Analog
 * GPIO_PinSpeed      : Output speed
 * GPIO_PinPuPdControl: Pull-up / Pull-down configuration
 * GPIO_PinOPType     : Push-pull or Open-drain
 * GPIO_PinAltFunMode : Alternate function selection (0 to 15)
 */

typedef struct
{
    GPIO_RegDef_t *pGPIOx;

    uint8_t GPIO_PinNumber;
    uint8_t GPIO_PinMode;
    uint8_t GPIO_PinSpeed;
    uint8_t GPIO_PinPuPdControl;
    uint8_t GPIO_PinOPType;
    uint8_t GPIO_PinAltFunMode;

} GPIO_PinConfig_t;


/************************************************************
 * 7. GPIO INITIALIZATION AND DEINITIALIZATION
 ************************************************************/

void GPIO_Init(const GPIO_PinConfig_t *pGPIOConfig);

void GPIO_DeInit(GPIO_RegDef_t *pGPIOx);


/************************************************************
 * 8. GPIO PERIPHERAL CLOCK CONTROL
 ************************************************************/

void GPIO_PerClockControl(GPIO_RegDef_t *pGPIOx,
                          uint8_t EnorDi);


/************************************************************
 * 9. GPIO INPUT READ FUNCTIONS
 ************************************************************/

uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx,
                              uint8_t PinNumber);

uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx);


/************************************************************
 * 10. GPIO OUTPUT WRITE FUNCTIONS
 ************************************************************/

void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx,
                           uint8_t PinNumber,
                           uint8_t Value);

void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx,
                            uint16_t Value);


/************************************************************
 * 11. GPIO OUTPUT TOGGLE FUNCTION
 ************************************************************/

void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx,
                          uint8_t PinNumber);


/************************************************************
 * 12. ATOMIC GPIO SET / RESET FUNCTIONS
 ************************************************************/

void GPIO_SetOutputPin(GPIO_RegDef_t *pGPIOx,
                       uint8_t PinNumber);

void GPIO_ResetOutputPin(GPIO_RegDef_t *pGPIOx,
                         uint8_t PinNumber);


/************************************************************
 * 13. GPIO CONFIGURATION LOCK FUNCTION
 ************************************************************/

uint8_t GPIO_LockPin(GPIO_RegDef_t *pGPIOx,
                     uint8_t PinNumber);


#endif /* STM32F446XX_GPIO_DRIVER_H */
