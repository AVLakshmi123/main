
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/sys/printk.h>

/* Get LED and button from Device Tree aliases */
#define LED_NODE    DT_ALIAS(led0)
#define BUTTON_NODE DT_ALIAS(sw0)


//#define TD_BLINK_PERIOD_MS 1000

/* GPIO specifications */
static const struct gpio_dt_spec led =
    GPIO_DT_SPEC_GET(LED_NODE, gpios);

static const struct gpio_dt_spec button =
    GPIO_DT_SPEC_GET(BUTTON_NODE, gpios);

/* GPIO callback structure */
static struct gpio_callback button_cb;

/* Button interrupt callback */
static void button_pressed(const struct device *dev,
                           struct gpio_callback *cb,
                           uint32_t pins)
{
    int state;

    /* Read button state */
    state = gpio_pin_get_dt(&button);

    if (state < 0) {
        return;
    }

    /* Turn LED ON when button is pressed */
    gpio_pin_set_dt(&led, state);

    if (state) {
        printf("Button pressed - LED ON\n");
    } else {
        printf("Button released - LED OFF\n");
    }
}

int main(void)
{
    int ret;

    /* Check GPIO devices */
    if (!gpio_is_ready_dt(&led) ||
        !gpio_is_ready_dt(&button)) {
        printf("GPIO device not ready\n");
        return 0;
    }

    /* Configure LED as output */
    ret = gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
    if (ret < 0) {
        printf("LED configuration failed\n");
        return 0;
    }

    /* Configure button as input */
    ret = gpio_pin_configure_dt(&button, GPIO_INPUT);
    if (ret < 0) {
        printf("Button configuration failed\n");
        return 0;
    }

    /* Initialize callback */
    gpio_init_callback(&button_cb,
                       button_pressed,
                       BIT(button.pin));

    /* Register callback */
    ret = gpio_add_callback(button.port, &button_cb);
    if (ret < 0) {
        printf("Callback registration failed\n");
        return 0;
    }

    /* Enable interrupt on both edges */
    ret = gpio_pin_interrupt_configure_dt(
              &button,
              GPIO_INT_EDGE_BOTH);

    if (ret < 0) {
        printf("Interrupt configuration failed\n");
        return 0;
    }

    printf("Button LED application started\n");

    while (1) {
        k_msleep(CONFIG_MY_LED_DELAY);
    }

    return 0;
}

