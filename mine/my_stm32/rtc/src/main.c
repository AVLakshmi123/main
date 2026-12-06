
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/sys/printk.h>

/* I2C1 controller */
#define I2C_NODE DT_NODELABEL(i2c1)

/* DS1307 7-bit I2C address */
#define DS1307_ADDR 0x68

/* DS1307 register addresses */
#define REG_SECONDS  0x00

static const struct device *i2c_dev =
    DEVICE_DT_GET(I2C_NODE);

/* Convert BCD to decimal */
static uint8_t bcd_to_dec(uint8_t value)
{
    return ((value >> 4) * 10) + (value & 0x0F);
}

/* Read date and time from DS1307 */
static int ds1307_read_time(uint8_t *data)
{
    uint8_t reg = REG_SECONDS;

    return i2c_write_read(i2c_dev,
                          DS1307_ADDR,
                          &reg, 1,
                          data, 7);
}

static int ds1307_test_read(void)
{
    uint8_t reg = 0x00;
    uint8_t seconds = 0;

    int ret = i2c_write_read(i2c_dev,
                             0x68,
                             &reg,
                             1,
                             &seconds,
                             1);

    if (ret == 0) {
        printk("DS1307 ACK received!\n");
        printk("Raw seconds register: 0x%02X\n", seconds);
    } else {
        printk("DS1307 register read failed: %d\n", ret);
    }

    return ret;
}




int main(void)
{
    uint8_t rtc[7];
    int ret;

    printk("\nDS1307 RTC I2C Test\n");

    if (!device_is_ready(i2c_dev)) {
        printk("ERROR: I2C2 device is not ready!\n");
        return 0;
    }

    printk("I2C2 initialized successfully\n");

while (1) {
        ds1307_test_read();
        k_sleep(K_SECONDS(2));
    }



while (1) {
        ds1307_test_read();
        k_sleep(K_SECONDS(2));
    }





   while (1) {

        ret = ds1307_read_time(rtc);

        if (ret != 0) {
            printk("ERROR: DS1307 I2C read failed: %d\n", ret);
            k_sleep(K_SECONDS(2));
            continue;
        }

        /* Check oscillator halt bit */
        if (rtc[0] & 0x80) {
            printk("WARNING: DS1307 oscillator is stopped (CH=1)\n");
        }

        /* Convert seconds and minutes */
        uint8_t seconds = bcd_to_dec(rtc[0] & 0x7F);
        uint8_t minutes = bcd_to_dec(rtc[1] & 0x7F);

        /* Convert hours (12-hour or 24-hour mode) */
        uint8_t hours;

        if (rtc[2] & 0x40) {
            /* 12-hour mode */
            hours = bcd_to_dec(rtc[2] & 0x1F);

            if (rtc[2] & 0x20) {
                hours = (hours % 12) + 12;
            } else {
                hours = hours % 12;
            }
        } else {
            /* 24-hour mode */
            hours = bcd_to_dec(rtc[2] & 0x3F);
        }

        /* Convert date */
        uint8_t date  = bcd_to_dec(rtc[4] & 0x3F);
        uint8_t month = bcd_to_dec(rtc[5] & 0x1F);
        uint8_t year  = bcd_to_dec(rtc[6]);

        printk("--------------------------------\n");
        printk("RTC DATE : 20%02u-%02u-%02u\n",
               year, month, date);

        printk("RTC TIME : %02u:%02u:%02u\n",
               hours, minutes, seconds);

        printk("--------------------------------\n");

        k_sleep(K_SECONDS(1));
    }

    return 0;
}


