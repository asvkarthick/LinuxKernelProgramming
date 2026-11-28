#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/kthread.h>
#include <linux/semaphore.h>
#include <linux/delay.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Kernel Lab");
MODULE_DESCRIPTION("Semaphore Synchronization Lab");

/* Setting up a counting semaphore that permits up to 2 concurrent users */
static struct semaphore lab_sem;
static int concurrent_users = 0;
static struct task_struct *threads[3];

static int sem_worker(void *data) {
    int id = (int)(long)data;
    
    while (!kthread_should_stop()) {
        if (down_interruptible(&lab_sem))
            break;
            
        /* Critical Section */
        concurrent_users++;
        pr_info("[Semaphore-Lab] Thread %d acquired lock. Concurrent Count: %d\n", id, concurrent_users);
        
        msleep(400); /* Simulate work */
        
        concurrent_users--;
        pr_info("[Semaphore-Lab] Thread %d releasing lock.\n", id);
        up(&lab_sem);
        
        msleep(300);
    }
    return 0;
}

static int __init sem_lab_init(void) {
    pr_info("[Semaphore-Lab] Loading Semaphore Module\n");
    sema_init(&lab_sem, 2); /* Capacity limit = 2 threads */
    threads[0] = kthread_run(sem_worker, (void *)1, "sem_thread_1");
    threads[1] = kthread_run(sem_worker, (void *)2, "sem_thread_2");
    threads[2] = kthread_run(sem_worker, (void *)3, "sem_thread_3");
    return 0;
}

static void __exit sem_lab_exit(void) {
    kthread_stop(threads[0]);
    kthread_stop(threads[1]);
    kthread_stop(threads[2]);
    pr_info("[Semaphore-Lab] Module unloaded successfully\n");
}

module_init(sem_lab_init);
module_exit(sem_lab_exit);
