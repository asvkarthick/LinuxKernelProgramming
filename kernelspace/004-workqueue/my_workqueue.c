#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/workqueue.h>
#include <linux/delay.h>
#include <linux/sched.h>
#include <linux/preempt.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Kernel Lab Facilitator");
MODULE_DESCRIPTION("Isolated Workqueue Lab Module");
MODULE_VERSION("1.0");

static struct workqueue_struct *lab_wq = NULL;
static struct work_struct lab_work;

/* Workqueue callback handler */
static void lab_work_fn(struct work_struct *work) {
    pr_info("workqueue_lab: Work item execution started.\n");
    pr_info("workqueue_lab: Context Check -> Comm: %s, PID: %d, in_interrupt: %d, in_atomic: %d\n",
            current->comm, current->pid, (int)in_interrupt(), (int)in_atomic());
    
    /* Completely safe to block or sleep here */
    msleep(1000);
    pr_info("workqueue_lab: Work item execution finished.\n");
}

static int __init workqueue_lab_init(void) {
    pr_info("workqueue_lab: Initializing module.\n");
    
    /* Create a dedicated single-threaded workqueue */
    lab_wq = create_singlethread_workqueue("lab_dedicated_wq");
    if (!lab_wq) {
        pr_err("workqueue_lab: Failed to create workqueue.\n");
        return -ENOMEM;
    }
    
    /* Bind the callback execution function */
    INIT_WORK(&lab_work, lab_work_fn);
    
    /* Queue the work item for execution */
    queue_work(lab_wq, &lab_work);
    
    return 0;
}

static void __exit workqueue_lab_exit(void) {
    /* Flush pending work and destroy the queue infrastructure safely */
    if (lab_wq) {
        destroy_workqueue(lab_wq);
    }
    pr_info("workqueue_lab: Module unloaded safely.\n");
}

module_init(workqueue_lab_init);
module_exit(workqueue_lab_exit);
