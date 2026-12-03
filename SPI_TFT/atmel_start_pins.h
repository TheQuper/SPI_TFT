/*
 * Code generated from Atmel Start.
 *
 * This file will be overwritten when reconfiguring your Atmel Start project.
 * Please copy examples or other code you want to keep to a separate file
 * to avoid losing it when reconfiguring.
 */
#ifndef ATMEL_START_PINS_H_INCLUDED
#define ATMEL_START_PINS_H_INCLUDED

#include <hal_gpio.h>

// SAMD21 has 8 pin functions

#define GPIO_PIN_FUNCTION_A 0
#define GPIO_PIN_FUNCTION_B 1
#define GPIO_PIN_FUNCTION_C 2
#define GPIO_PIN_FUNCTION_D 3
#define GPIO_PIN_FUNCTION_E 4
#define GPIO_PIN_FUNCTION_F 5
#define GPIO_PIN_FUNCTION_G 6
#define GPIO_PIN_FUNCTION_H 7

#define XPT2046_IRQ GPIO(GPIO_PORTA, 2)
#define ILI9341_MOSI_PIN GPIO(GPIO_PORTA, 4)
#define ILI9341_SCK_PIN GPIO(GPIO_PORTA, 5)
#define ILI9341_MISO_PIN GPIO(GPIO_PORTA, 6)
#define ILI9341_CS_PIN GPIO(GPIO_PORTA, 7)
#define ILI9341_DC_PIN GPIO(GPIO_PORTA, 8)
#define ILI9341_RST_PIN GPIO(GPIO_PORTA, 9)
#define XPT2046_CS GPIO(GPIO_PORTA, 16)
#define XPT2046_SCK GPIO(GPIO_PORTA, 17)
#define XPT2046_MISO GPIO(GPIO_PORTA, 18)
#define XPT2046_MOSI GPIO(GPIO_PORTA, 19)

#endif // ATMEL_START_PINS_H_INCLUDED
