
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/adc.h>
#include <zephyr/sys/printk.h>
#include <stdint.h>

#define ADC_NODE DT_PATH(zephyr_user)
#define ADC_RESOLUTION 12

/* ADC1 channel 10: PC0 */
static const struct adc_dt_spec lm35_adc =
    ADC_DT_SPEC_GET_BY_IDX(ADC_NODE, 0);

int main(void)
{
    int ret;
    int32_t raw_value;
    int32_t voltage_mv;
    int32_t temperature_mc;

    uint16_t sample_buffer;

    struct adc_sequence sequence = {
        .buffer = &sample_buffer,
        .buffer_size = sizeof(sample_buffer),
        .resolution = ADC_RESOLUTION,
    };

    printk("\n");
    printk("====================================\n");
    printk(" STM32F401 LM35 TEMPERATURE TEST\n");
    printk(" ADC1 CHANNEL 10 - PC0\n");
    printk("====================================\n");

    /* Check ADC device */
    if (!adc_is_ready_dt(&lm35_adc)) {
        printk("ERROR: ADC1 device is not ready\n");
        return 0;
    }

    printk("ADC1 device ready\n");

    /* Configure ADC channel */
    ret = adc_channel_setup_dt(&lm35_adc);

    if (ret != 0) {
        printk("ADC channel setup failed: %d\n", ret);
        return 0;
    }

    printk("ADC channel 10 configured successfully\n");

    /* Initialize ADC sequence */
    ret = adc_sequence_init_dt(&lm35_adc, &sequence);

    if (ret != 0) {
        printk("ADC sequence initialization failed: %d\n", ret);
        return 0;
    }

    while (1) {

        /* Read ADC */
        ret = adc_read(lm35_adc.dev, &sequence);

        if (ret != 0) {
            printk("ADC read failed: %d\n", ret);
            k_sleep(K_SECONDS(1));
            continue;
        }

        raw_value = sample_buffer;

        /* Convert raw ADC value into millivolts */
        voltage_mv = raw_value;

        ret = adc_raw_to_millivolts_dt(
            &lm35_adc,
            &voltage_mv
        );

        if (ret != 0) {
            printk("ADC voltage conversion failed: %d\n", ret);
            k_sleep(K_SECONDS(1));
            continue;
        }

        /*
         * LM35 sensitivity = 10 mV / degree Celsius.
         *
         * temperature in milli-degrees Celsius:
         * voltage_mv * 100
         */
        temperature_mc = voltage_mv * 100;

        printk("\nADC RAW VALUE : %d\n", raw_value);
        printk("VOLTAGE       : %d mV\n", voltage_mv);

        printk("TEMPERATURE   : %d.%02d C\n",
               temperature_mc / 1000,
               (temperature_mc % 1000) / 10);

        printk("------------------------------------\n");

        k_sleep(K_SECONDS(1));
    }

    return 0;
}

