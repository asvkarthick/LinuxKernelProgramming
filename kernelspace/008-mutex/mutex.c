#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/kthread.h>
#include <linux/mutex.h>
#include <linux/delay.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Kernel Lab");
MODULE_DESCRIPTION("Mutex Synchronization Lab");

static DEFINE_MUTEX(lab_mutex);
static int shared_resource = 0;
static struct task_struct *threads[2];

static int mutex_worker(void *data) {
    int id = (int)(long)data;
    
    while (!kthread_should_stop()) {
        mutex_lock(&lab_mutex);
        
        /* Critical Section */
        pr_info("[Mutex-Lab] Thread %d entered critical section. Shared variable: %d\n", id, shared_resource);
        shared_resource++;
        
        /* Simulating work by sleeping safely inside process context mutex */
        msleep(200);
        
        shared_resource--;
        pr_info("[Mutex-Lab] Thread %d leaving critical section. Shared variable: %d\n", id, shared_resource);
        
        mutex_unlock(&lab_mutex);
        
        msleep(500); /* Rest between iterations */
    }
    return 0;
}

static int __init mutex_lab_init(void) {
    pr_info("[Mutex-Lab] Loading Mutex Synchronization Module\n");
    threads[0] = kthread_run(mutex_worker, (void *)1, "mutex_thread_1");
    threads[1] = kthread_run(mutex_worker, (void *)2, "mutex_thread_2");
    return 0;
}

static void __exit mutex_lab_exit(void) {
    kthread_stop(threads[0]);
    kthread_stop(threads[1]);
    pr_info("[Mutex-Lab] Module unloaded successfully\n");
}

module_init(mutex_lab_init);
module_exit(mutex_lab_exit);
