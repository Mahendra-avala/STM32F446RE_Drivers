#ifndef STM32F446XX_H
#define STM32F446XX_H

#include <stdint.h>

/************************************************************
 * 1. BASE ADDRESS DEFINITIONS
 ************************************************************/

/* Peripheral Base Addresses */

#define PERIPH_BASEADDR          0x40000000UL

#define APB1PERIPH_BASEADDR      PERIPH_BASEADDR
#define APB2PERIPH_BASEADDR      0x40010000UL

#define AHB1PERIPH_BASEADDR      0x40020000UL
#define AHB2PERIPH_BASEADDR      0x50000000UL


/************************************************************
 * 2. RCC BASE ADDRESS
 ************************************************************/

#define RCC_BASEADDR             (AHB1PERIPH_BASEADDR + 0x3800UL)


/************************************************************
 * 3. GPIO BASE ADDRESSES
 ************************************************************/

#define GPIOA_BASEADDR           (AHB1PERIPH_BASEADDR + 0x0000UL)
#define GPIOB_BASEADDR           (AHB1PERIPH_BASEADDR + 0x0400UL)
#define GPIOC_BASEADDR           (AHB1PERIPH_BASEADDR + 0x0800UL)
#define GPIOD_BASEADDR           (AHB1PERIPH_BASEADDR + 0x0C00UL)
#define GPIOE_BASEADDR           (AHB1PERIPH_BASEADDR + 0x1000UL)
#define GPIOF_BASEADDR           (AHB1PERIPH_BASEADDR + 0x1400UL)
#define GPIOG_BASEADDR           (AHB1PERIPH_BASEADDR + 0x1800UL)
#define GPIOH_BASEADDR           (AHB1PERIPH_BASEADDR + 0x1C00UL)


/************************************************************
 * 4. GENERAL MACROS
 ************************************************************/

#define ENABLE                  1U
#define DISABLE                 0U

#define SET                     ENABLE
#define RESET                   DISABLE

#define HIGH                    SET
#define LOW                     RESET


/************************************************************
 * 5. GPIO REGISTER DEFINITION STRUCTURE
 ************************************************************/

typedef struct
{
    volatile uint32_t MODER;       /* GPIO port mode register       */
    volatile uint32_t OTYPER;      /* GPIO port output type register */
    volatile uint32_t OSPEEDR;     /* GPIO port output speed register */
    volatile uint32_t PUPDR;       /* GPIO port pull-up/pull-down register */
    volatile uint32_t IDR;         /* GPIO port input data register */
    volatile uint32_t ODR;         /* GPIO port output data register */
    volatile uint32_t BSRR;        /* GPIO port bit set/reset register */
    volatile uint32_t LCKR;        /* GPIO port configuration lock register */
    volatile uint32_t AFR[2];      /* Alternate function registers */

} GPIO_RegDef_t;


/************************************************************
 * 6. RCC REGISTER DEFINITION STRUCTURE
 ************************************************************/

typedef struct
{
    volatile uint32_t CR;          /* Clock control register */
    volatile uint32_t PLLCFGR;     /* PLL configuration register */
    volatile uint32_t CFGR;        /* Clock configuration register */
    volatile uint32_t CIR;         /* Clock interrupt register */

    volatile uint32_t AHB1RSTR;    /* AHB1 peripheral reset register */
    volatile uint32_t AHB2RSTR;    /* AHB2 peripheral reset register */
    volatile uint32_t AHB3RSTR;    /* AHB3 peripheral reset register */

    uint32_t RESERVED0;

    volatile uint32_t APB1RSTR;    /* APB1 peripheral reset register */
    volatile uint32_t APB2RSTR;    /* APB2 peripheral reset register */

    uint32_t RESERVED1[2];

    volatile uint32_t AHB1ENR;     /* AHB1 peripheral clock enable register */

} RCC_RegDef_t;


/************************************************************
 * 7. PERIPHERAL REGISTER DEFINITIONS
 ************************************************************/

/* GPIO Peripheral Definitions */

#define GPIOA    ((GPIO_RegDef_t *)GPIOA_BASEADDR)
#define GPIOB    ((GPIO_RegDef_t *)GPIOB_BASEADDR)
#define GPIOC    ((GPIO_RegDef_t *)GPIOC_BASEADDR)
#define GPIOD    ((GPIO_RegDef_t *)GPIOD_BASEADDR)
#define GPIOE    ((GPIO_RegDef_t *)GPIOE_BASEADDR)
#define GPIOF    ((GPIO_RegDef_t *)GPIOF_BASEADDR)
#define GPIOG    ((GPIO_RegDef_t *)GPIOG_BASEADDR)
#define GPIOH    ((GPIO_RegDef_t *)GPIOH_BASEADDR)


/* RCC Peripheral Definition */

#define RCC      ((RCC_RegDef_t *)RCC_BASEADDR)


/************************************************************
 * 8. GPIO CLOCK ENABLE/DISABLE BIT POSITIONS
 ************************************************************/

#define GPIOA_PCLK_EN            0U
#define GPIOB_PCLK_EN            1U
#define GPIOC_PCLK_EN            2U
#define GPIOD_PCLK_EN            3U
#define GPIOE_PCLK_EN            4U
#define GPIOF_PCLK_EN            5U
#define GPIOG_PCLK_EN            6U
#define GPIOH_PCLK_EN            7U


/************************************************************
 * 9. GPIO RESET BIT POSITIONS
 ************************************************************/

#define GPIOA_REG_RESET          0U
#define GPIOB_REG_RESET          1U
#define GPIOC_REG_RESET          2U
#define GPIOD_REG_RESET          3U
#define GPIOE_REG_RESET          4U
#define GPIOF_REG_RESET          5U
#define GPIOG_REG_RESET          6U
#define GPIOH_REG_RESET          7U


#endif /* STM32F446XX_H */
