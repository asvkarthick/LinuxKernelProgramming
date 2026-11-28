#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/kthread.h>
#include <linux/delay.h>
#include <linux/slab.h>
#include <linux/rcupdate.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Kernel Lab Practitioner");
MODULE_DESCRIPTION("Module 3: Read-Copy-Update Demonstration");

struct config_data {
    int value;
    struct rcu_head rcu;
};

static struct config_data __rcu *global_ptr;
static DEFINE_SPINLOCK(writer_lock); /* Serializes multiple updaters */
static struct task_struct *rcu_rd, *rcu_wr;

static int rcu_reader_fn(void *data) {
    struct config_data *local_p;
    while (!kthread_should_stop()) {
        rcu_read_lock(); /* Lockless atomic boundary marker */
        local_p = rcu_dereference(global_ptr);
        if (local_p) {
            pr_info("[rcu_lab] Lockless Reader observed value = %d\n", local_p->value);
        }
        rcu_read_unlock();
        msleep(300);
    }
    return 0;
}

static int rcu_writer_fn(void *data) {
    int i = 0;
    while (!kthread_should_stop()) {
        struct config_data *new_data = kmalloc(sizeof(struct config_data), GFP_KERNEL);
        if (!new_data)
            continue;
        new_data->value = ++i * 11;

        spin_lock(&writer_lock);
        struct config_data *old_data = rcu_dereference_protected(global_ptr, lockdep_is_held(&writer_lock));
        
        rcu_assign_pointer(global_ptr, new_data);
        spin_unlock(&writer_lock);

        pr_info("[rcu_lab] Writer changed pointer over to value = %d. Waiting for Grace Period...\n", new_data->value);
        
        /* Block until all active pre-existing rcu_read_lock blocks expire */
        synchronize_rcu();
        
        pr_info("[rcu_lab] Grace Period concluded. Reclaiming old structural block.\n");
        kfree(old_data);

        msleep(1500);
    }
    return 0;
}

static int __init rcu_lab_init(void) {
    struct config_data *initial = kmalloc(sizeof(struct config_data), GFP_KERNEL);
    if (!initial) return -ENOMEM;
    initial->value = 0;
    RCU_INIT_POINTER(global_ptr, initial);

    pr_info("[rcu_lab] Initializing Advanced RCU Demonstration Module\n");
    rcu_rd = kthread_run(rcu_reader_fn, NULL, "rcu_reader_task");
    rcu_wr = kthread_run(rcu_writer_fn, NULL, "rcu_writer_task");
    return 0;
}

static void __exit rcu_lab_exit(void) {
    kthread_stop(rcu_rd);
    kthread_stop(rcu_wr);
    
    /* Cleanup trailing configuration allocations */
    struct config_data *final_p = rcu_dereference_protected(global_ptr, 1);
    kfree(final_p);
    pr_info("[rcu_lab] Advanced RCU Module Unloaded\n");
}

module_init(rcu_lab_init);
module_exit(rcu_lab_exit);
