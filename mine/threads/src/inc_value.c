#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

/* Thread stack sizes */
#define STACK_SIZE 1024

/* Thread priorities */
#define PRIORITY 5

/* Thread stack allocation */
K_THREAD_STACK_DEFINE(thread1_stack, STACK_SIZE);
K_THREAD_STACK_DEFINE(thread2_stack, STACK_SIZE);

/* Thread control blocks */
static struct k_thread thread1_data;
static struct k_thread thread2_data;

int count=0;

/* Thread 1 function */
void thread1_function(void *arg1, void *arg2, void *arg3)
{
    while (1)
    {
        printk("Thread 1 is executing\n");
	count++;
	printf("thread1 count:%d\n",count);
       // k_msleep(1000);
    }
}

/* Thread 2 function */
void thread2_function(void *arg1, void *arg2, void *arg3)
{
    while (1)
    {
        printk("Thread 2 is executing\n");
	count--;
	printf("thread2 count is %d\n",count);
       // k_msleep(1000);
    }
}

int main(void)
{
    printk("Main function started\n");

    /* Create Thread 1 */
    k_thread_create(&thread1_data,
                    thread1_stack,
                    STACK_SIZE,
                    thread1_function,
                    NULL, NULL, NULL,
                    PRIORITY,
                    0,
                    K_NO_WAIT);

    /* Create Thread 2 */
    k_thread_create(&thread2_data,
                    thread2_stack,
                    STACK_SIZE,
                    thread2_function,
                    NULL, NULL, NULL,
                    PRIORITY,
                    0,
                    K_NO_WAIT);

    return 0;
}
