#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#include "my_gpio.h"

int main(void)
{
    int ret;

    printk("Custom STM32 GPIO Driver\n");

    /* Initialize GPIOD */
    ret = my_gpio_init('D');

    if (ret != 0) {
        printk("GPIO initialization failed\n");
        return 0;
    }

    /* Configure PD12 as output */
    ret = my_gpio_configure('D', 12, MY_GPIO_OUTPUT);

    if (ret != 0) {
        printk("GPIO configuration failed\n");
        return 0;
    }

    while (1) {

        my_gpio_toggle('D', 12);

        printk("PD12 toggled\n");

        k_sleep(K_MSEC(500));
    }

    return 0;
}
