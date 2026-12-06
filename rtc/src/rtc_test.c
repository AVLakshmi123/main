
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

/* Convert BCD to decimal */
static uint8_t bcd_to_decimal(uint8_t value)
{
    return ((value >> 4) * 10) + (value & 0x0F);
}


/* Set DS1307 date and time */

static int rtc_set_time(void)
{
    uint8_t data[8];

    data[0] = 0x00;  // Starting register address

    data[1] = 0x00;  // Seconds
    data[2] = 0x34;  // Minutes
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


/* Read all seven time/date registers */
static int ds1307_read_time(uint8_t *data)
{
    uint8_t reg = DS1307_REG_SECONDS;

    return i2c_write_read(i2c_dev,
                          DS1307_ADDR,
                          &reg,
                          1,
                          data,
                          7);
}

static int rtc_start_oscillator(void)
{
    uint8_t reg = 0x00;
    uint8_t sec;

    int ret;

    /* Read seconds register */
    ret = i2c_write_read(i2c_dev,
                         DS1307_ADDR,
                         &reg, 1,
                         &sec, 1);

    if (ret < 0) {
        return ret;
    }

    /* Clear Clock Halt bit */
    sec &= 0x7F;

    /* Write seconds register back */
    uint8_t data[2] = {
        0x00,
        sec
    };

    ret = i2c_write(i2c_dev,
                    data,
                    sizeof(data),
                    DS1307_ADDR);

    if (ret < 0) {
        return ret;
    }

    printk("DS1307 oscillator started successfully\n");

    return 0;
}



int main(void)
{
    int ret;
    uint8_t rtc_data[7];

    uint8_t seconds;
    uint8_t minutes;
    uint8_t hours;
    uint8_t day;
    uint8_t date;
    uint8_t month;
    uint8_t year;

    printk("\n");
    printk("================================\n");
    printk(" DS1307 RTC TEST USING I2C1\n");
    printk("================================\n");

    /* Check I2C1 device */
    if (!device_is_ready(i2c_dev)) {
        printk("ERROR: I2C1 device is not ready\n");
        return 0;
    }

    printk("I2C1 initialized successfully\n");
    printk("DS1307 address: 0x%02X\n", DS1307_ADDR);
    ret = rtc_start_oscillator();

    if (ret < 0) {
    printk("RTC oscillator start failed: %d\n", ret);
    }

    /* Set RTC only once */
  //  rtc_set_time();


    while (1) {

        /* Read RTC registers */
        ret = ds1307_read_time(rtc_data);

        if (ret != 0) {
            printk("ERROR: DS1307 I2C read failed: %d\n", ret);
            k_sleep(K_SECONDS(2));
            continue;
        }

        /* Check clock-halt bit */
        if (rtc_data[0] & 0x80) {
            printk("WARNING: DS1307 oscillator is stopped (CH bit set)\n");
            k_sleep(K_SECONDS(2));
            continue;
        }

        /* Convert BCD values */
        seconds = bcd_to_decimal(rtc_data[0] & 0x7F);
        minutes = bcd_to_decimal(rtc_data[1] & 0x7F);

        /* Handle both 12-hour and 24-hour modes */
        if (rtc_data[2] & 0x40) {

            /* 12-hour mode */
            uint8_t hour12 = bcd_to_decimal(rtc_data[2] & 0x1F);
            uint8_t is_pm = (rtc_data[2] & 0x20) ? 1 : 0;

            hours = hour12 % 12;
            if (is_pm) {
                hours += 12;
            }

        } else {

            /* 24-hour mode */
            hours = bcd_to_decimal(rtc_data[2] & 0x3F);
        }

        day   = bcd_to_decimal(rtc_data[3] & 0x07);
        date  = bcd_to_decimal(rtc_data[4] & 0x3F);
        month = bcd_to_decimal(rtc_data[5] & 0x1F);
        year  = bcd_to_decimal(rtc_data[6]);

        /* Display RTC values */
        printk("\nRTC DATE: 20%02d-%02d-%02d\n",
               year, month, date);

        printk("RTC TIME: %02d:%02d:%02d\n",
               hours, minutes, seconds);

        printk("WEEKDAY: %d\n", day);

        printk("--------------------------------\n");

        k_sleep(K_SECONDS(1));
    }

    return 0;
}

