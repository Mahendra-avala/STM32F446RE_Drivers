STM32F446RE GPIO Driver

Overview

A reusable, register-level GPIO driver developed for the STM32F446RE microcontroller.

This project implements GPIO peripheral configuration and control using direct memory-mapped register access, without relying on the STM32 Hardware Abstraction Layer (HAL).

The objective is to build a modular embedded driver library with readable, reusable, and well-documented code.

Hardware and Development Environment

- Microcontroller: STM32F446RE
- Development Board: NUCLEO-F446RE
- IDE: STM32CubeIDE
- Language: Embedded C
- Programming Approach: Bare-metal / Register-level programming
- Driver Dependency: No STM32 HAL

Features

- GPIO peripheral clock enable and disable
- GPIO initialization and deinitialization
- Input, output, alternate-function and analog modes
- Push-pull and open-drain output configuration
- Four output speed configurations
- Pull-up and pull-down configuration
- Input pin and port reading
- Output pin and port writing
- Atomic output set and reset using BSRR
- Output pin toggling
- GPIO pin locking using LCKR
- Input validation and register-level configuration

Project Structure

STM32F446RE_Drivers/
│
├── Drivers/
│   ├── Inc/
│   │   ├── stm32f446xx.h
│   │   └── stm32f446xx_gpio_driver.h
│   │
│   └── Src/
│       └── stm32f446xx_gpio_driver.c
│
├── Inc/
├── Src/
├── Startup/
├── Examples/
│   └── GPIO/
│       ├── gpio_input_output.c
│       ├── gpio_pull_configuration.c
│       ├── gpio_alternate_function.c
│       └── gpio_advanced_configuration.c
│
├── README.md
├── STM32F446RETX_FLASH.ld
└── STM32F446RETX_RAM.ld

GPIO Registers Used

Register| Purpose
MODER| GPIO pin mode selection
OTYPER| Output type configuration
OSPEEDR| Output speed configuration
PUPDR| Pull-up/pull-down configuration
IDR| Input data register
ODR| Output data register
BSRR| Atomic bit set/reset
AFRL / AFRH| Alternate function selection
LCKR| GPIO configuration locking

Driver APIs

Function| Description
"GPIO_Init()"| Initializes a GPIO pin
"GPIO_DeInit()"| Resets a GPIO port
"GPIO_PerClockControl()"| Enables/disables GPIO clock
"GPIO_ReadFromInputPin()"| Reads an input pin
"GPIO_ReadFromInputPort()"| Reads an entire input port
"GPIO_WriteToOutputPin()"| Writes to an output pin
"GPIO_WriteToOutputPort()"| Writes to an output port
"GPIO_ToggleOutputPin()"| Toggles an output pin
"GPIO_SetOutputPin()"| Sets an output pin
"GPIO_ResetOutputPin()"| Resets an output pin
"GPIO_LockPin()"| Locks a GPIO pin configuration

Example Programs

Four standalone reference examples are provided in "Examples/GPIO/".

1. GPIO Input and Output

File: "gpio_input_output.c"

- Configures PA5 as an output.
- Configures PC13 as an input.
- Uses the onboard user button to control the onboard LED.

2. Pull-up and Pull-down Configuration

File: "gpio_pull_configuration.c"

- Demonstrates GPIO input pull-up configuration.
- Demonstrates GPIO input pull-down configuration.
- Uses PA0 as the input and PA5 as the LED output.

3. Alternate Function Configuration

File: "gpio_alternate_function.c"

- Configures PA6 in alternate-function mode.
- Selects AF2 for TIM3_CH1.

4. Advanced GPIO Configuration

File: "gpio_advanced_configuration.c"

- Demonstrates all four output speed settings.
- Configures push-pull and open-drain output types.
- Demonstrates GPIO pin locking using LCKR.

Note: Each example contains its own "main()" function. They are standalone reference programs and should not be compiled together. The "Examples/" directory is kept outside the active build source locations.

Hardware Testing

The GPIO driver has been tested on the NUCLEO-F446RE development board.

Test| Result
GPIO initialization| Passed
Input pin reading| Passed
Output pin writing| Passed
Pull-up configuration| Passed
Pull-down configuration| Passed
Port-level read/write| Passed
BSRR set/reset| Passed
Output toggle| Passed
GPIO pin locking| Passed
GPIO peripheral reset| Passed
Clock enable/disable| Passed
Alternate function configuration| Passed — debugger verified
Output speed configurations| Passed — debugger verified
Push-pull/open-drain configuration| Passed — debugger verified

Design Considerations

- Uses direct register access instead of HAL.
- Uses bit masking and read-modify-write operations for register configuration.
- Uses BSRR for atomic output set/reset operations.
- Includes input validation for GPIO configuration parameters.
- Keeps peripheral clock control separate from GPIO initialization.
- Uses a modular driver structure for future peripheral expansion.

Future Improvements

- External interrupt (EXTI) support
- GPIO interrupt callback implementation
- Additional edge-case testing
- More API usage examples
- Integration with other STM32 peripheral drivers

Author

Developed as part of an independent STM32 embedded driver development project.