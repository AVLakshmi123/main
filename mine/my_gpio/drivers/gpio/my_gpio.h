#ifndef MY_GPIO_H
#define MY_GPIO_H

#include <stdint.h>

/* GPIO modes */
#define MY_GPIO_INPUT   0
#define MY_GPIO_OUTPUT  1

/* GPIO port addresses for STM32F407 */
#define GPIOA_BASE  0x40020000U
#define GPIOB_BASE  0x40020400U
#define GPIOC_BASE  0x40020800U
#define GPIOD_BASE  0x40020C00U

/* RCC AHB1 peripheral clock enable register */
#define RCC_AHB1ENR  0x40023830U

int my_gpio_init(char port);

int my_gpio_configure(char port,
                      uint8_t pin,
                      uint8_t mode);

int my_gpio_write(char port,
                  uint8_t pin,
                  uint8_t value);

int my_gpio_read(char port,
                 uint8_t pin);

int my_gpio_toggle(char port,
                   uint8_t pin);

#endif
