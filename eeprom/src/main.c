
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/sys/printk.h>

/* I2C1 controller */
#define I2C_NODE DT_NODELABEL(i2c1)

/* AT24C02 7-bit I2C address */
#define EEPROM_ADDR 0x50

/* EEPROM memory location */
#define EEPROM_MEM_ADDR 0x10

static const struct device *i2c_dev =
    DEVICE_DT_GET(I2C_NODE);

/* Write one byte to EEPROM */
static int eeprom_write_byte(uint8_t mem_addr,
                             uint8_t data)
{
    uint8_t tx_buf[2];

    tx_buf[0] = mem_addr;
    tx_buf[1] = data;

    return i2c_write(i2c_dev,
                     tx_buf,
                     sizeof(tx_buf),
                     EEPROM_ADDR);
}

/* Read one byte from EEPROM */
static int eeprom_read_byte(uint8_t mem_addr,
                            uint8_t *data)
{
    return i2c_write_read(i2c_dev,
                          EEPROM_ADDR,
                          &mem_addr,
                          1,
                          data,
                          1);
}

int main(void)
{
    int ret;
    uint8_t write_data = 0x55;
    uint8_t read_data = 0x00;

    printk("\nAT24C02 EEPROM I2C1 TEST\n");

    /* Check I2C1 initialization */
    if (!device_is_ready(i2c_dev)) {
        printk("ERROR: I2C1 is not ready\n");
        return 0;
    }

    printk("I2C1 initialized successfully\n");

    /* Write data */
    printk("Writing 0x%02X at EEPROM address 0x%02X\n",
           write_data, EEPROM_MEM_ADDR);

    ret = eeprom_write_byte(EEPROM_MEM_ADDR,
                            write_data);

    if (ret != 0) {
        printk("EEPROM WRITE FAILED: %d\n", ret);
        return 0;
    }

    printk("EEPROM write command successful\n");

    /* Wait for internal EEPROM write cycle */
    k_sleep(K_MSEC(10));

    /* Read data */
    ret = eeprom_read_byte(EEPROM_MEM_ADDR,
                           &read_data);

    if (ret != 0) {
        printk("EEPROM READ FAILED: %d\n", ret);
        return 0;
    }

    printk("EEPROM read successful\n");
    printk("Written data = 0x%02X\n", write_data);
    printk("Read data    = 0x%02X\n", read_data);

    /* Verify */
    if (write_data == read_data) {
        printk("EEPROM TEST PASSED!\n");
    } else {
        printk("EEPROM TEST FAILED: DATA MISMATCH\n");
    }

    while (1) {
        k_sleep(K_SECONDS(5));
    }

    return 0;
}

