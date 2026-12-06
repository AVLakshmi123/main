/*in zephyr rtos create one thread with thread define and another with thread create and let both print three times and then join them */



#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#define STACK_SIZE 1024
#define PRIORITY 5

/* Stack for dynamically created thread */
K_THREAD_STACK_DEFINE(thread2_stack, STACK_SIZE);

struct k_thread thread2_data;

/* Thread 1 function */
void thread1_function(void *p1, void *p2, void *p3)
{
    int i;

    for (i = 0; i < 3; i++)
    {
        printk("Thread 1: Iteration %d\n", i + 1);
       // k_msleep(500);
    }

    printk("Thread 1 completed\n");
}

/* Thread 2 function */
void thread2_function(void *p1, void *p2, void *p3)
{
    int i;

    for (i = 0; i < 3; i++)
    {
        printk("Thread 2: Iteration %d\n", i + 1);
       // k_msleep(500);
    }

    printk("Thread 2 completed\n");
}

/* Static thread definition */
K_THREAD_DEFINE(thread1_id,
                STACK_SIZE,
                thread1_function,
                NULL, NULL, NULL,
                PRIORITY,
                0,
                0);

int main(void)
{
    k_tid_t thread2_id;

    printk("Main thread started\n");

    /* Dynamically create Thread 2 */
    thread2_id = k_thread_create(
                    &thread2_data,
                    thread2_stack,
                    K_THREAD_STACK_SIZEOF(thread2_stack),
                    thread2_function,
                    NULL, NULL, NULL,
                    PRIORITY,
                    0,
                    K_NO_WAIT);

    printk("Both threads created\n");

    /* Wait for Thread 1 to finish */
    k_thread_join(thread1_id, K_FOREVER);

    printk("Thread 1 joined successfully\n");

    /* Wait for Thread 2 to finish */
    k_thread_join(thread2_id, K_FOREVER);

    printk("Thread 2 joined successfully\n");

    printk("Main thread completed\n");

    return 0;
}

