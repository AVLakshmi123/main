
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/sys/printk.h>
#include <stdint.h>

#define I2C_NODE DT_NODELABEL(i2c1)
#define DS1307_ADDR 0x68

static const struct device *i2c_dev =
    DEVICE_DT_GET(I2C_NODE);

int main(void)
{
    int ret;
    uint8_t reg = 0x00;
    uint8_t seconds = 0;

    printk("\nDS1307 I2C1 DIAGNOSTIC TEST\n");

    if (!device_is_ready(i2c_dev)) {
        printk("I2C1 device not ready\n");
        return 0;
    }

    printk("I2C1 initialized successfully\n");

    while (1) {
        printk("\nTesting DS1307 address 0x68...\n");

        ret = i2c_write(i2c_dev, &reg, 1, DS1307_ADDR);

        if (ret != 0) {
            printk("REGISTER ADDRESS WRITE FAILED: %d\n", ret);
        } else {
            printk("REGISTER ADDRESS WRITE SUCCESS\n");

            ret = i2c_read(i2c_dev, &seconds, 1,
                           DS1307_ADDR);

            if (ret != 0) {
                printk("RTC DATA READ FAILED: %d\n", ret);
            } else {
                printk("RTC SECONDS REGISTER: 0x%02X\n",
                       seconds);
            }
        }

        k_sleep(K_SECONDS(2));
    }

    return 0;
}

