
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/sys/printk.h>
#include <stdint.h>
#include <errno.h>

#define RTC_ADDR       0x68

#define RTC_SECONDS    0x00

/* I2C1 controller */
#define I2C_NODE       DT_NODELABEL(i2c1)

static const struct device *i2c_dev =
    DEVICE_DT_GET(I2C_NODE);

/* Convert BCD to decimal */
static uint8_t bcd_to_decimal(uint8_t bcd)
{
    return ((bcd >> 4) * 10) + (bcd & 0x0F);
}

/* Read date and time from DS1307 */
static int rtc_read_time(void)
{
    uint8_t reg = RTC_SECONDS;
    uint8_t data[7];

    int ret;

    /* Read seven consecutive RTC registers */
    ret = i2c_write_read(i2c_dev,
                         RTC_ADDR,
                         &reg,
                         1,
                         data,
                         sizeof(data));

    if (ret < 0)
    {
        printk("RTC I2C read failed: %d\n", ret);
        return ret;
    }

    /* Check clock halt bit */
/*    if (data[0] & 0x80)
    {
        printk("RTC oscillator is stopped (CH bit set)\n");
        return -EIO;
    }
*/

    /* Extract seconds and minutes */
    uint8_t seconds = bcd_to_decimal(data[0] & 0x7F);
    uint8_t minutes = bcd_to_decimal(data[1] & 0x7F);

    /* Extract hours: support both 12-hour and 24-hour modes */
    uint8_t hours;

    if (data[2] & 0x40)
    {
        /* 12-hour mode */
        uint8_t h12 = bcd_to_decimal(data[2] & 0x1F);
        uint8_t pm = (data[2] & 0x20) ? 1 : 0;

        hours = h12 % 12;
        if (pm)
        {
            hours += 12;
        }
    }
    else
    {
        /* 24-hour mode */
        hours = bcd_to_decimal(data[2] & 0x3F);
    }

    /* Extract date information */
    uint8_t day   = bcd_to_decimal(data[3] & 0x07);
    uint8_t date  = bcd_to_decimal(data[4] & 0x3F);
    uint8_t month = bcd_to_decimal(data[5] & 0x1F);
    uint16_t year = 2000 + bcd_to_decimal(data[6]);

    static const char *days[] =
    {
        "Invalid",
        "Sunday",
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday",
        "Saturday"
    };

    if (day < 1 || day > 7 ||
        date < 1 || date > 31 ||
        month < 1 || month > 12 ||
        hours > 23 || minutes > 59 || seconds > 59)
    {
        printk("Invalid RTC register data\n");
        return -EINVAL;
    }

    /* Print RTC information */
    printk("\n========== RTC DATA ==========\n");

    printk("Date : %02u-%02u-%04u\n",
           date, month, year);

    printk("Day  : %s\n", days[day]);

    printk("Time : %02u:%02u:%02u\n",
           hours, minutes, seconds);

    printk("==============================\n");

    return 0;
}

int main(void)
{
    printk("\n");
    printk("================================\n");
    printk("   DS1307 RTC DATE TIME TEST\n");
    printk("================================\n");

    /* Check I2C device */
    if (!device_is_ready(i2c_dev))
    {
        printk("ERROR: I2C1 device not ready!\n");
        return 0;
    }

    printk("I2C1 initialized successfully\n");

    while (1)
    {
        rtc_read_time();

        k_sleep(K_SECONDS(1));
    }

    return 0;
}

