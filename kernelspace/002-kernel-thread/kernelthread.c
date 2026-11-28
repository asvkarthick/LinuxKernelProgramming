#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/kthread.h>
#include <linux/delay.h>
#include <linux/sched.h>
#include <linux/preempt.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Kernel Lab Facilitator");
MODULE_DESCRIPTION("Isolated Linux Kernel Thread Lab Module");
MODULE_VERSION("1.0");

static struct task_struct *lab_kthread = NULL;

static int lab_kthread_fn(void *data) {
    pr_info("kthread_lab: Thread started.\n");
    
    while (!kthread_should_stop()) {
        pr_info("kthread_lab: Context Check -> Comm: %s, PID: %d, in_interrupt: %d, in_atomic: %d\n",
                current->comm, current->pid, (int)in_interrupt(), (int)in_atomic());
        
        /* kthreads are allowed to sleep/block */
        msleep(2000);
    }
    
    pr_info("kthread_lab: Thread preparing to exit.\n");
    return 0;
}

static int __init kthread_lab_init(void) {
    pr_info("kthread_lab: Initializing module.\n");
    
    lab_kthread = kthread_run(lab_kthread_fn, NULL, "lab-worker-thread");
    if (IS_ERR(lab_kthread)) {
        pr_err("kthread_lab: Failed to create kernel thread.\n");
        return PTR_ERR(lab_kthread);
    }
    
    return 0;
}

static void __exit kthread_lab_exit(void) {
    if (lab_kthread) {
        kthread_stop(lab_kthread);
        pr_info("kthread_lab: Module unloaded safely.\n");
    }
}

module_init(kthread_lab_init);
module_exit(kthread_lab_exit);
