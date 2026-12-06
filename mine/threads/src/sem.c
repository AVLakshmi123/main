
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#define STACK_SIZE 1024
#define PRIORITY 5

int count = 0;

/* Semaphore definitions */
K_SEM_DEFINE(inc_sem, 1, 1);
K_SEM_DEFINE(dec_sem, 0, 1);

/* Thread 1: Increment */
void increment_thread(void *p1, void *p2, void *p3)
{
    int i;

    for (i = 0; i < 3; i++)
    {
        /* Wait until increment is allowed */
        k_sem_take(&inc_sem, K_FOREVER);

        count++;

        printk("Increment Thread: count = %d\n", count);

        /* Allow decrement thread */
        k_sem_give(&dec_sem);
    }
}

/* Thread 2: Decrement */
void decrement_thread(void *p1, void *p2, void *p3)
{
    int i;

    for (i = 0; i < 3; i++)
    {
        /* Wait until decrement is allowed */
        k_sem_take(&dec_sem, K_FOREVER);

        count--;

        printk("Decrement Thread: count = %d\n", count);

        /* Allow increment thread */
        k_sem_give(&inc_sem);
    }
}

/* Create two threads */
K_THREAD_DEFINE(inc_id,
                STACK_SIZE,
                increment_thread,
                NULL, NULL, NULL,
                PRIORITY,
                0,
                0);

K_THREAD_DEFINE(dec_id,
                STACK_SIZE,
                decrement_thread,
                NULL, NULL, NULL,
                PRIORITY,
                0,
                0);

/*int main(void)
{
    printk("Main thread started\n");

     Wait for both threads to finish 
    k_thread_join(inc_id, K_FOREVER);
    k_thread_join(dec_id, K_FOREVER);

    printk("Both threads completed\n");
    printk("Final count = %d\n", count);

    return 0;
}*/

