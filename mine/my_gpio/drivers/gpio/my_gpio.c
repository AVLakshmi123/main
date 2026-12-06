#include "my_gpio.h"
#include <errno.h>

/* GPIO register offsets */
#define GPIO_MODER    0x00U
#define GPIO_OTYPER   0x04U
#define GPIO_OSPEEDR  0x08U
#define GPIO_PUPDR    0x0CU
#define GPIO_IDR      0x10U
#define GPIO_ODR      0x14U
#define GPIO_BSRR     0x18U

/* Register access */
#define REG32(addr) (*(volatile uint32_t *)(addr))

/* Get GPIO port base address */
static uint32_t get_gpio_base(char port)
{
    switch (port) {
    case 'A': return GPIOA_BASE;
    case 'B': return GPIOB_BASE;
    case 'C': return GPIOC_BASE;
    case 'D': return GPIOD_BASE;
    default:  return 0;
    }
}

/* Enable GPIO peripheral clock */
int my_gpio_init(char port)
{
    uint32_t clock_bit;

    switch (port) {
    case 'A': clock_bit = (1U << 0); break;
    case 'B': clock_bit = (1U << 1); break;
    case 'C': clock_bit = (1U << 2); break;
    case 'D': clock_bit = (1U << 3); break;
    default:
        return -EINVAL;
    }

    REG32(RCC_AHB1ENR) |= clock_bit;

    /* Read back to allow clock enable to take effect */
    (void)REG32(RCC_AHB1ENR);

    return 0;
}

/* Configure GPIO pin */
int my_gpio_configure(char port, uint8_t pin, uint8_t mode)
{
    uint32_t base;
    uint32_t shift;

    if (pin > 15U ||
        (mode != MY_GPIO_INPUT && mode != MY_GPIO_OUTPUT)) {
        return -EINVAL;
    }

    base = get_gpio_base(port);

    if (base == 0U) {
        return -EINVAL;
    }

    /* Enable port clock */
    if (my_gpio_init(port) != 0) {
        return -EINVAL;
    }

    shift = pin * 2U;

    /* Configure input/output mode */
    REG32(base + GPIO_MODER) &= ~(3U << shift);
    REG32(base + GPIO_MODER) |= ((uint32_t)mode << shift);

    /* Push-pull output */
    REG32(base + GPIO_OTYPER) &= ~(1U << pin);

    /* Low speed */
    REG32(base + GPIO_OSPEEDR) &= ~(3U << shift);

    /* No pull-up or pull-down */
    REG32(base + GPIO_PUPDR) &= ~(3U << shift);

    return 0;
}

/* Write HIGH or LOW */
int my_gpio_write(char port, uint8_t pin, uint8_t value)
{
    uint32_t base;

    if (pin > 15U || value > 1U) {
        return -EINVAL;
    }

    base = get_gpio_base(port);

    if (base == 0U) {
        return -EINVAL;
    }

    if (value) {
        /* Set pin HIGH */
        REG32(base + GPIO_BSRR) = (1U << pin);
    } else {
        /* Reset pin LOW */
        REG32(base + GPIO_BSRR) = (1U << (pin + 16U));
    }

    return 0;
}

/* Read GPIO input */
int my_gpio_read(char port, uint8_t pin)
{
    uint32_t base;

    if (pin > 15U) {
        return -EINVAL;
    }

    base = get_gpio_base(port);

    if (base == 0U) {
        return -EINVAL;
    }

    return (REG32(base + GPIO_IDR) >> pin) & 1U;
}

/* Toggle GPIO output */
int my_gpio_toggle(char port, uint8_t pin)
{
    uint32_t base;
    uint32_t value;

    if (pin > 15U) {
        return -EINVAL;
    }

    base = get_gpio_base(port);

    if (base == 0U) {
        return -EINVAL;
    }

    value = (REG32(base + GPIO_ODR) >> pin) & 1U;

    return my_gpio_write(port, pin, !value);
}
