
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

/* FIFO data structure */
struct data_item {
    void *fifo_reserved;  // Required by Zephyr FIFO
    int value;
};

/* Define FIFO */
K_FIFO_DEFINE(my_fifo);

/* Producer thread */
void producer_thread(void *p1, void *p2, void *p3)
{
    struct data_item *item;

    int count = 1;

    while (1) {

        item = k_malloc(sizeof(struct data_item));

        if (item != NULL) {

            item->value = count++;

            /* Insert data into FIFO */
            k_fifo_put(&my_fifo, item);

            printk("Producer: Inserted %d\n",
                   item->value);
        }

        k_msleep(1000);
    }
}

/* Consumer thread */
void consumer_thread(void *p1, void *p2, void *p3)
{
    struct data_item *item;

    while (1) {

        /* Get data from FIFO */
        item = k_fifo_get(&my_fifo, K_FOREVER);

        if (item != NULL) {

            printk("Consumer: Received %d\n",
                   item->value);

            /* Free allocated memory */
            k_free(item);
        }
    }
}

/* Thread definitions */
K_THREAD_DEFINE(producer_id,
                1024,
                producer_thread,
                NULL, NULL, NULL,
                5, 0, 0);

K_THREAD_DEFINE(consumer_id,
                1024,
                consumer_thread,
                NULL, NULL, NULL,
                5, 0, 0);

