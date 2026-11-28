#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/kthread.h>
#include <linux/delay.h>
#include <linux/rwlock.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Kernel Lab Practitioner");
MODULE_DESCRIPTION("Module 1: Reader-Writer Spinlock Demonstration");

static DEFINE_RWLOCK(my_rwlock);
static int shared_counter = 0;
static struct task_struct *reader1, *reader2, *writer1;

static int rwlock_reader_fn(void *data) {
    long id = (long)data;
    while (!kthread_should_stop()) {
        read_lock(&my_rwlock);
        pr_info("[rwlock_lab] Reader %ld read counter = %d | atomic = %d\n", 
                id, shared_counter, in_atomic());
        read_unlock(&my_rwlock);
        msleep(400);
    }
    return 0;
}

static int rwlock_writer_fn(void *data) {
    while (!kthread_should_stop()) {
        write_lock(&my_rwlock);
        shared_counter += 10;
        pr_info("[rwlock_lab] Writer modified counter to = %d\n", shared_counter);
        write_unlock(&my_rwlock);
        msleep(1000);
    }
    return 0;
}

static int __init rwlock_lab_init(void) {
    pr_info("[rwlock_lab] Initializing Advanced Spinlock Module\n");
    reader1 = kthread_run(rwlock_reader_fn, (void *)1, "rwlock_rd1");
    reader2 = kthread_run(rwlock_reader_fn, (void *)2, "rwlock_rd2");
    writer1 = kthread_run(rwlock_writer_fn, NULL, "rwlock_wr1");
    return 0;
}

static void __exit rwlock_lab_exit(void) {
    kthread_stop(reader1);
    kthread_stop(reader2);
    kthread_stop(writer1);
    pr_info("[rwlock_lab] Advanced Spinlock Module Unloaded\n");
}

module_init(rwlock_lab_init);
module_exit(rwlock_lab_exit);
