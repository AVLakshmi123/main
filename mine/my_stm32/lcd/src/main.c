
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/sys/printk.h>

/* LCD GPIO port */
#define LCD_PORT_NODE DT_NODELABEL(gpiob)

/* LCD pin mapping from schematic */
#define LCD_D4  0   /* PB0 */
#define LCD_D5  1   /* PB1 */
#define LCD_D6  2   /* PB2 */
#define LCD_D7  3   /* PB3 */
#define LCD_RS  4   /* PB4 */
#define LCD_RW  5   /* PB5 */
#define LCD_EN  8   /* PB8 */

static const struct device *lcd_gpio;

/* Set the four data pins */
static void lcd_data_pins(uint8_t data)
{
    gpio_pin_set(lcd_gpio, LCD_D4, (data >> 0) & 1);
    gpio_pin_set(lcd_gpio, LCD_D5, (data >> 1) & 1);
    gpio_pin_set(lcd_gpio, LCD_D6, (data >> 2) & 1);
    gpio_pin_set(lcd_gpio, LCD_D7, (data >> 3) & 1);
}

/* Generate enable pulse */
static void lcd_enable_pulse(void)
{
    gpio_pin_set(lcd_gpio, LCD_EN, 1);
    k_busy_wait(2);

    gpio_pin_set(lcd_gpio, LCD_EN, 0);
    k_busy_wait(50);
}

/* Send one 4-bit nibble */
static void lcd_write_nibble(uint8_t nibble)
{
    lcd_data_pins(nibble & 0x0F);
    lcd_enable_pulse();
}

/* Send command or character */
static void lcd_write(uint8_t value, int rs)
{
    gpio_pin_set(lcd_gpio, LCD_RS, rs);

    /* RW = 0 means write */
    gpio_pin_set(lcd_gpio, LCD_RW, 0);

    /* Upper four bits */
    lcd_write_nibble(value >> 4);

    /* Lower four bits */
    lcd_write_nibble(value & 0x0F);
}

static void lcd_command(uint8_t command)
{
    lcd_write(command, 0);

    if (command == 0x01 || command == 0x02) {
        k_msleep(2);
    }
}

static void lcd_data(uint8_t data)
{
    lcd_write(data, 1);
}

static void lcd_init(void)
{
    /* Wait for LCD power-up */
    k_msleep(50);

    gpio_pin_set(lcd_gpio, LCD_RS, 0);
    gpio_pin_set(lcd_gpio, LCD_RW, 0);
    gpio_pin_set(lcd_gpio, LCD_EN, 0);

    /* HD44780 initialization sequence */
    lcd_write_nibble(0x03);
    k_msleep(5);

    lcd_write_nibble(0x03);
    k_busy_wait(150);

    lcd_write_nibble(0x03);
    k_busy_wait(150);

    /* Select 4-bit interface */
    lcd_write_nibble(0x02);

    /* 4-bit, 2-line, 5x8 font */
    lcd_command(0x28);

    /* Display ON, cursor OFF */
    lcd_command(0x0C);

    /* Entry mode: increment cursor */
    lcd_command(0x06);

    /* Clear display */
    lcd_command(0x01);
}

static void lcd_set_cursor(uint8_t row, uint8_t column)
{
    uint8_t address;

    address = (row == 0) ? 0x00 : 0x40;
    address += column;

    lcd_command(0x80 | address);
}

static void lcd_print(const char *str)
{
    while (*str) {
        lcd_data((uint8_t)*str++);
    }
}

int main(void)
{
    int ret;

    printk("\n16x2 LCD GPIO TEST\n");

    lcd_gpio = DEVICE_DT_GET(LCD_PORT_NODE);

    if (!device_is_ready(lcd_gpio)) {
        printk("ERROR: GPIOB is not ready\n");
        return 0;
    }

    /* Configure LCD pins as outputs */
    const uint8_t lcd_pins[] = {
        LCD_D4, LCD_D5, LCD_D6, LCD_D7,
        LCD_RS, LCD_RW, LCD_EN
    };

    for (int i = 0; i < ARRAY_SIZE(lcd_pins); i++) {
        ret = gpio_pin_configure(
            lcd_gpio,
            lcd_pins[i],
            GPIO_OUTPUT_INACTIVE
        );

        if (ret < 0) {
            printk("GPIO configuration failed: %d\n", ret);
            return 0;
        }
    }

    printk("GPIOB LCD pins configured\n");

    lcd_init();

    lcd_set_cursor(0, 0);
    lcd_print("LCD TEST SUCCESS");

    lcd_set_cursor(1, 0);
    lcd_print("STM32F401 Zephyr");

    printk("LCD initialization completed\n");

    while (1) {
        k_sleep(K_SECONDS(1));
    }

    return 0;
}

