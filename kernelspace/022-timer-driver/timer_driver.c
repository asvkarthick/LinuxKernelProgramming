#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/timer.h>
#include <linux/jiffies.h>

#define TIMER_INTERVAL_MS 1000

static struct timer_list my_timer;
static int count = 0;

/* Timer callback function (runs in softirq/interrupt context) */
static void timer_callback(struct timer_list *t)
{
    count++;
    pr_info("timer_driver: Timer expired! Callback count = %d, jiffies = %lu\n",
            count, jiffies);

    /* Re-arm the timer to make it periodic */
    mod_timer(&my_timer, jiffies + msecs_to_jiffies(TIMER_INTERVAL_MS));
}

static int __init timer_driver_init(void)
{
    pr_info("timer_driver: Initializing module!\n");

    /* Setup timer and bind the callback */
    timer_setup(&my_timer, timer_callback, 0);

    /* Start the timer */
    mod_timer(&my_timer, jiffies + msecs_to_jiffies(TIMER_INTERVAL_MS));

    pr_info("timer_driver: Timer started with %d ms interval\n", TIMER_INTERVAL_MS);
    return 0;
}

static void __exit timer_driver_exit(void)
{
    timer_delete_sync(&my_timer);
    pr_info("timer_driver: Timer deleted and module unloaded!\n");
}

module_init(timer_driver_init);
module_exit(timer_driver_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Karthick Kumaran");
MODULE_DESCRIPTION("Simple Kernel Timer callback module");
