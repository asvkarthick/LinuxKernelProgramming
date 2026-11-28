#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/kthread.h>
#include <linux/spinlock.h>
#include <linux/delay.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Kernel Lab");
MODULE_DESCRIPTION("Spinlock Synchronization Lab");

static DEFINE_SPINLOCK(lab_spinlock);
static int shared_resource = 0;
static struct task_struct *threads[2];

static int spinlock_worker(void *data) {
    int id = (int)(long)data;
    unsigned long flags;
    
    while (!kthread_should_stop()) {
        /* spin_lock_irqsave saves interrupt states and disables local interrupts */
        spin_lock_irqsave(&lab_spinlock, flags);
        
        /* Critical Section - DO NOT SLEEP OR CALL MSLEEP HERE */
        shared_resource++;
        pr_info("[Spinlock-Lab] Thread %d inside lock. Resource: %d\n", id, shared_resource);
        
        /* Safe delay inside atomic context */
        udelay(50); 
        
        shared_resource--;
        spin_unlock_irqrestore(&lab_spinlock, flags);
        
        msleep(500); /* Outside lock context, safe to sleep */
    }
    return 0;
}

static int __init spinlock_lab_init(void) {
    pr_info("[Spinlock-Lab] Loading Spinlock Synchronization Module\n");
    threads[0] = kthread_run(spinlock_worker, (void *)1, "spin_thread_1");
    threads[1] = kthread_run(spinlock_worker, (void *)2, "spin_thread_2");
    return 0;
}

static void __exit spinlock_lab_exit(void) {
    kthread_stop(threads[0]);
    kthread_stop(threads[1]);
    pr_info("[Spinlock-Lab] Module unloaded successfully\n");
}

module_init(spinlock_lab_init);
module_exit(spinlock_lab_exit);
