#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/sys/printk.h>
#include <stdint.h>

/* Use I2C1: PB6 = SCL, PB7 = SDA */
#define I2C_NODE DT_NODELABEL(i2c1)

/* DS1307 7-bit I2C address */
#define DS1307_ADDR 0x68

/* DS1307 starting register */
#define DS1307_REG_SECONDS 0x00

static const struct device *i2c_dev =
    DEVICE_DT_GET(I2C_NODE);


/* Set DS1307 date and time */

static int rtc_set_time(void)
{
    uint8_t data[8];

    data[0] = 0x00;  // Starting register address

    data[1] = 0x00;  // Seconds
    data[2] = 0x18;  // Minutes
    data[3] = 0x15;  // Hours (15 = 3 PM)
    data[4] = 0x06;  // Day (Saturday)
    data[5] = 0x05;  // Date
    data[6] = 0x12;  // Month
    data[7] = 0x26;  // Year (2026)

    int ret = i2c_write(i2c_dev,
                        data,
                        sizeof(data),
                        DS1307_ADDR);

    if (ret < 0) {
        printk("RTC time setting failed: %d\n", ret);
        return ret;
    }

    printk("RTC date and time updated successfully\n");

    return 0;
}




int main(void)
{
    if (!device_is_ready(i2c_dev)) {
        printk("I2C not ready\n");
        return 0;
    }

    printk("I2C1 initialized successfully\n");

    /* Set RTC only once */
    rtc_set_time();

    while (1) {
        uint8_t sec, min, hour;
        uint8_t day, date, month, year;

        int ret = rtc_read_time(&sec, &min, &hour,
                                &day, &date, &month, &year);

        if (ret == 0) {
            printk("Date: %02u-%02u-20%02u\n",
                   date, month, year);

            printk("Time: %02u:%02u:%02u\n",
                   hour, min, sec);
        } else {
            printk("RTC read failed: %d\n", ret);
        }

        k_sleep(K_SECONDS(1));
    }

    return 0;
}
