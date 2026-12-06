
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/sys/printk.h>

#define I2C_NODE    DT_NODELABEL(i2c2)
#define DS1307_ADDR 0x68

static const struct device *i2c_dev =
    DEVICE_DT_GET(I2C_NODE);

static int ds1307_test(void)
{
    uint8_t reg = 0x00;
    uint8_t seconds = 0;
    int ret;

    printk("\n--- DS1307 I2C TEST ---\n");

    /* Step 1: Send register address 0x00 */
    ret = i2c_write(i2c_dev, &reg, 1, DS1307_ADDR);

    if (ret != 0) {
        printk("STEP 1 FAILED: I2C write error: %d\n", ret);
        return ret;
    }

    printk("STEP 1 SUCCESS: Register address written\n");

    /* Step 2: Read one byte from RTC */
    ret = i2c_read(i2c_dev, &seconds, 1, DS1307_ADDR);

    if (ret != 0) {
        printk("STEP 2 FAILED: I2C read error: %d\n", ret);
        return ret;
    }

    printk("STEP 2 SUCCESS: RTC responded\n");
    printk("Raw seconds register = 0x%02X\n", seconds);

    return 0;
}

int main(void)
{
    printk("\nDS1307 RTC Diagnostic Test\n");

    if (!device_is_ready(i2c_dev)) {
        printk("ERROR: I2C2 is not ready\n");
        return 0;
    }

    printk("I2C2 initialized successfully\n");

    while (1) {
        ds1307_test();
        k_sleep(K_SECONDS(2));
    }

    return 0;
}

