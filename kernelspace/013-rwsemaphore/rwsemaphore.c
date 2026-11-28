#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/kthread.h>
#include <linux/delay.h>
#include <linux/rwsem.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Kernel Lab Practitioner");
MODULE_DESCRIPTION("Module 2: Reader-Writer Semaphore Demonstration");

static DECLARE_RWSEM(my_rwsem);
static int shared_resource = 100;
static struct task_struct *rd_task, *wr_task;

static int rwsem_reader_fn(void *data) {
    while (!kthread_should_stop()) {
        down_read(&my_rwsem);
        pr_info("[rwsem_lab] Reader acquired down_read: value = %d\n", shared_resource);
        msleep(200); /* Sleeping is permitted inside an rw_semaphore context */
        up_read(&my_rwsem);
        msleep(500);
    }
    return 0;
}

static int rwsem_writer_fn(void *data) {
    while (!kthread_should_stop()) {
        down_write(&my_rwsem);
        shared_resource += 50;
        pr_info("[rwsem_lab] Writer acquired down_write: mutated value = %d\n", shared_resource);
        msleep(300); /* Emulate structural write operations */
        up_write(&my_rwsem);
        msleep(1200);
    }
    return 0;
}

static int __init rwsem_lab_init(void) {
    pr_info("[rwsem_lab] Initializing Advanced Semaphore Module\n");
    rd_task = kthread_run(rwsem_reader_fn, NULL, "rwsem_rd");
    wr_task = kthread_run(rwsem_writer_fn, NULL, "rwsem_wr");
    return 0;
}

static void __exit rwsem_lab_exit(void) {
    kthread_stop(rd_task);
    kthread_stop(wr_task);
    pr_info("[rwsem_lab] Advanced Semaphore Module Unloaded\n");
}

module_init(rwsem_lab_init);
module_exit(rwsem_lab_exit);
