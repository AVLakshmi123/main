/*#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>


#define BUF_SIZE 1
#define INACTIVE -1
#define PRIORITY 5

K_MSGQ_DEFINE(my_msgq, sizeof(char), BUF_SIZE, 1);

void producer_function(void *rec, void *p2, void *p3)
{
     

        int data = 2;
	
          k_msgq_put(&my_msgq, &data, K_NO_WAIT);
          k_sleep(K_MSEC(100));

          k_msgq_get(&my_msgq,&data, K_NO_WAIT);
	  printf("prod received data :%d\n",data);
                
             //   k_msgq_put_front(&my_msgq, &urgent_data);
}

void consumer_function(void *p1, void *p2, void *p3)
{
        int received_data=0;
             k_msgq_get(&my_msgq, &received_data, K_NO_WAIT);
	     printf("in consumer func data rec:%d\n",received_data);
            received_data--;

              k_msgq_put(&my_msgq, &received_data, K_NO_WAIT);

       // printk("consumer got sequence: %d\n", received_data);

}


K_THREAD_DEFINE(producer_thread, 2048, producer_function,
        NULL, NULL, NULL, PRIORITY, 0, 0);

K_THREAD_DEFINE(consumer_thread, 2048, consumer_function,
        NULL, NULL, NULL, PRIORITY+1, 0, 0);

	*/







#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#define STACK_SIZE 1024
#define PRIORITY 5
#define QUEUE_SIZE 5

/* Message queues */
K_MSGQ_DEFINE(msgq_1, sizeof(int), QUEUE_SIZE, 4);
K_MSGQ_DEFINE(msgq_2, sizeof(int), QUEUE_SIZE, 4);

/* Thread stacks */
K_THREAD_STACK_DEFINE(thread1_stack, STACK_SIZE);
K_THREAD_STACK_DEFINE(thread2_stack, STACK_SIZE);

/* Thread objects */
struct k_thread thread1_data;
struct k_thread thread2_data;

/* Thread 1: Increment and receive */
void thread1_function(void *p1, void *p2, void *p3)
{
    int count = 10;
    int received_data;
    int i;

    for (i = 0; i < 3; i++)
    {
        /* Increment local variable */
        count++;

        printk("\nThread 1: Incremented value = %d\n", count);

        /* Send data to Thread 2 */
        k_msgq_put(&msgq_1, &count, K_FOREVER);

        printk("Thread 1: Sent value to Thread 2\n");

        /* Receive decremented value from Thread 2 */
        k_msgq_get(&msgq_2, &received_data, K_FOREVER);

        printk("Thread 1: Received value = %d\n",
               received_data);

        /* Update local variable */
        count = received_data;
    }

    printk("\nThread 1 completed\n");
}

/* Thread 2: Receive and decrement */
void thread2_function(void *p1, void *p2, void *p3)
{
    int received_data;
    int i;

    for (i = 0; i < 3; i++)
    {
        /* Receive data from Thread 1 */
        k_msgq_get(&msgq_1, &received_data, K_FOREVER);

        printk("\nThread 2: Received value = %d\n",
               received_data);

        /* Decrement received value */
        received_data--;

        printk("Thread 2: Decremented value = %d\n",
               received_data);

        /* Send data back to Thread 1 */
        k_msgq_put(&msgq_2, &received_data, K_FOREVER);

        printk("Thread 2: Sent value back to Thread 1\n");
    }

    printk("\nThread 2 completed\n");
}

int main(void)
{
    k_tid_t thread1_id;
    k_tid_t thread2_id;

    printk("Main thread started\n");

    /* Create Thread 1 */
    thread1_id = k_thread_create(
        &thread1_data,
        thread1_stack,
        K_THREAD_STACK_SIZEOF(thread1_stack),
        thread1_function,
        NULL, NULL, NULL,
        PRIORITY,
        0,
        K_NO_WAIT);

    /* Create Thread 2 */
    thread2_id = k_thread_create(
        &thread2_data,
        thread2_stack,
        K_THREAD_STACK_SIZEOF(thread2_stack),
        thread2_function,
        NULL, NULL, NULL,
        PRIORITY,
        0,
        K_NO_WAIT);

    /* Wait for both threads */
    k_thread_join(thread1_id, K_FOREVER);
    k_thread_join(thread2_id, K_FOREVER);

    printk("\nBoth threads completed\n");

    return 0;
}

