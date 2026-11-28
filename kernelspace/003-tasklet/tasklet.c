#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/interrupt.h>
#include <linux/sched.h>
#include <linux/preempt.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Kernel Lab Facilitator");
MODULE_DESCRIPTION("Isolated Tasklet Lab Module");
MODULE_VERSION("1.0");

/* Tasklet callback handler */
static void lab_tasklet_fn(struct tasklet_struct *t) {
    pr_info("tasklet_lab: Tasklet executing.\n");
    pr_info("tasklet_lab: Context Check -> Comm: %s, PID: %d, in_interrupt: %d, in_atomic: %d\n",
            current->comm, current->pid, (int)in_interrupt(), (int)in_atomic());
}

/* Declare the tasklet statically */
DECLARE_TASKLET(lab_tasklet, lab_tasklet_fn);

static int __init tasklet_lab_init(void) {
    pr_info("tasklet_lab: Initializing module. Scheduling tasklet now.\n");
    
    /* Schedule the tasklet to run in softirq context */
    tasklet_schedule(&lab_tasklet);
    
    return 0;
}

static void __exit tasklet_lab_exit(void) {
    /* Ensure the tasklet is terminated before removing module */
    tasklet_kill(&lab_tasklet);
    pr_info("tasklet_lab: Module unloaded safely.\n");
}

module_init(tasklet_lab_init);
module_exit(tasklet_lab_exit);
