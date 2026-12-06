#include <zephyr/kernel.h>
#include <zephyr/init.h>
#include <zephyr/sys/printk.h>
#include <stdbool.h>

/* Initialization stage identifiers */
enum boot_stage {
    STAGE_EARLY = 1,
    STAGE_PRE_KERNEL_1,
    STAGE_PRE_KERNEL_2,
    STAGE_POST_KERNEL,
    STAGE_APPLICATION
};

/* Variables that can be inspected through GDB */
volatile unsigned int boot_count = 0;
volatile enum boot_stage boot_trace[5];

/* Semaphore initialized during POST_KERNEL */
static struct k_sem boot_sem;

/* Record initialization stage in RAM */
static void record_stage(enum boot_stage stage)
{
    if (boot_count < 5) {
        boot_trace[boot_count] = stage;
        boot_count++;
    }
}

/* STAGE 1: EARLY */
static int early_init(void)
{
    record_stage(STAGE_EARLY);
    return 0;
}
SYS_INIT(early_init, EARLY, 50);

/* STAGE 2: PRE_KERNEL_1 */
static int pre_kernel_1_init(void)
{
    record_stage(STAGE_PRE_KERNEL_1);
    return 0;
}
SYS_INIT(pre_kernel_1_init, PRE_KERNEL_1, 50);

/* STAGE 3: PRE_KERNEL_2 */
static int pre_kernel_2_init(void)
{
    record_stage(STAGE_PRE_KERNEL_2);
    return 0;
}
SYS_INIT(pre_kernel_2_init, PRE_KERNEL_2, 50);

/* STAGE 4: POST_KERNEL */
static int post_kernel_init(void)
{
    record_stage(STAGE_POST_KERNEL);

    /* Kernel services are now available */
    k_sem_init(&boot_sem, 0, 1);
    k_sem_give(&boot_sem);
    return 0;
}
SYS_INIT(post_kernel_init, POST_KERNEL, 50);

/* STAGE 5: APPLICATION */
static int application_init(void)
{
    record_stage(STAGE_APPLICATION);
    return 0;
}
SYS_INIT(application_init, APPLICATION, 50);

/* Convert stage ID into readable name */
static const char *stage_name(enum boot_stage stage)
{
    switch (stage) {
    case STAGE_EARLY:
        return "EARLY";
    case STAGE_PRE_KERNEL_1:
        return "PRE_KERNEL_1";
    case STAGE_PRE_KERNEL_2:
        return "PRE_KERNEL_2";
    case STAGE_POST_KERNEL:
        return "POST_KERNEL";
    case STAGE_APPLICATION:
        return "APPLICATION";
    default:
        return "UNKNOWN";
    }
}

/* STAGE 6: MAIN APPLICATION */
int main(void)
{
    bool order_ok = (boot_count == 5);

    printk("\n");
    printk("=============================\n");
    printk("  ZEPHYR BOOT SEQUENCE DEMO\n");
    printk("=============================\n");

    for (unsigned int i = 0; i < boot_count; i++) {
        printk("[%u] %s executed\n", i + 1,
               stage_name(boot_trace[i]));

        if (boot_trace[i] != (enum boot_stage)(i + 1)) {
            order_ok = false;
        }
    }

    printk("[6] main() executed\n");
    printk("\nTotal init callbacks: %u\n", boot_count);
    printk("Boot order test: %s\n", order_ok ? "PASS" : "FAIL");

    if (k_sem_take(&boot_sem, K_NO_WAIT) == 0) {
        printk("POST_KERNEL semaphore test: PASS\n");
    } else {
        printk("POST_KERNEL semaphore test: FAIL\n");
    }

    while (1) {
        k_sleep(K_SECONDS(5));
    }
    return 0;
}
