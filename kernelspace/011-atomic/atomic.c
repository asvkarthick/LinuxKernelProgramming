#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/kthread.h>
#include <linux/atomic.h>
#include <linux/delay.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Kernel Lab");
MODULE_DESCRIPTION("Atomic Operations Lab");

static atomic_t atomic_counter = ATOMIC_INIT(0);
static struct task_struct *threads[2];

static int atomic_worker(void *data) {
    int id = (int)(long)data;
    
    while (!kthread_should_stop()) {
        /* Atomically incrementing shared variable without any traditional locks */
        atomic_inc(&atomic_counter);
        pr_info("[Atomic-Lab] Thread %d incremented counter to: %d\n", id, atomic_read(&atomic_counter));
        
        msleep(200);
        
        if (atomic_dec_and_test(&atomic_counter)) {
            pr_info("[Atomic-Lab] Thread %d decremented counter to exactly zero!\n", id);
        }
        
        msleep(400);
    }
    return 0;
}

static int __init atomic_lab_init(void) {
    pr_info("[Atomic-Lab] Loading Lockless Atomic Primitive Module\n");
    threads[0] = kthread_run(atomic_worker, (void *)1, "atomic_thread_1");
    threads[1] = kthread_run(atomic_worker, (void *)2, "atomic_thread_2");
    return 0;
}

static void __exit atomic_lab_exit(void) {
    kthread_stop(threads[0]);
    kthread_stop(threads[1]);
    pr_info("[Atomic-Lab] Module unloaded successfully\n");
}

module_init(atomic_lab_init);
module_exit(atomic_lab_exit);
