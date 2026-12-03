#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/mutex.h>
#include <linux/lockdep.h>

struct sensor_data {
    struct mutex lock;
    int reading_count;
    int last_value;
};

static struct sensor_data my_sensor;

/*
 * Helper function
 * Assume my_sensor.lock is ALREADY held by the caller
 */
static void __update_sensor_unlocked(struct sensor_data *dev, int new_val)
{
    lockdep_assert_held(&dev->lock);

    dev->last_value = new_val;
    dev->reading_count++;
    pr_info("Sensor updated: val=%d, count=%d\n",
	    dev->last_value, dev->reading_count);
}

static void update_sensor_safe(int val)
{
    mutex_lock(&my_sensor.lock);
    __update_sensor_unlocked(&my_sensor, val);
    mutex_unlock(&my_sensor.lock);
}

static void update_sensor_buggy(int val)
{
    /* This will trigger a lockdep warning splat in dmesg! */
    __update_sensor_unlocked(&my_sensor, val);
}

static int __init lockdep_demo_init(void)
{
    mutex_init(&my_sensor.lock);

    pr_info("Running safe update...\n");
    update_sensor_safe(50);

    pr_info("Running buggy update...\n");
    update_sensor_buggy(100);

    return 0;
}

static void __exit lockdep_demo_exit(void)
{
    pr_info("Lockdep demo unloaded\n");
}

module_init(lockdep_demo_init);
module_exit(lockdep_demo_exit);
MODULE_LICENSE("GPL");
