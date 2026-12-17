#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/kthread.h>
#include <linux/sched.h>
#include <linux/sched/signal.h>
#include <linux/delay.h>
#include <linux/atomic.h>
#include <linux/proc_fs.h>
#include <linux/uaccess.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Kernel Learner");
MODULE_DESCRIPTION("Example demonstrating kthread_create() and wake_up_process()");
MODULE_VERSION("1.0");

#define PROC_FILENAME "kthread_wakeup_trigger"

static struct task_struct *worker_task;
static struct proc_dir_entry *proc_entry;
static atomic_t work_pending = ATOMIC_INIT(0);
static atomic_t job_counter  = ATOMIC_INIT(0);

/*
 * Kernel thread entry point.
 * Sleeps in TASK_INTERRUPTIBLE until explicitly woken by wake_up_process()
 * or signaled to stop via kthread_stop().
 */
static int worker_thread_fn(void *data)
{
	pr_info("kthread_demo: worker thread started (PID=%d, comm=%s)",
		current->pid, current->comm);

	while (!kthread_should_stop()) {
		/*
		 * Set state BEFORE checking the condition to avoid lost wakeups.
		 */
		set_current_state(TASK_INTERRUPTIBLE);

		if (kthread_should_stop()) {
			__set_current_state(TASK_RUNNING);
			break;
		}

		if (atomic_read(&work_pending) == 0) {
			pr_info("kthread_demo: no work pending, calling schedule() to sleep...");
			schedule();
			/* Execution resumes here after wake_up_process() */
			__set_current_state(TASK_RUNNING);
			pr_info("kthread_demo: woken up! (work_pending=%d, should_stop=%d)",
				atomic_read(&work_pending), kthread_should_stop());
		} else {
			__set_current_state(TASK_RUNNING);
		}

		/* Consume and process all pending work items */
		while (atomic_read(&work_pending) > 0 && !kthread_should_stop()) {
			int job_id = atomic_inc_return(&job_counter);

			atomic_dec(&work_pending);
			pr_info("kthread_demo: processing job #%d on CPU %d",
				job_id, smp_processor_id());

			/* Simulate work (100 ms) */
			msleep(100);

			pr_info("kthread_demo: finished job #%d", job_id);
		}
	}

	pr_info("kthread_demo: worker thread exiting cleanly");
	return 0;
}

/*
 * Writing anything to /proc/kthread_wakeup_trigger queues a job
 * and calls wake_up_process() on the sleeping kthread.
 */
static ssize_t proc_trigger_write(struct file *file, const char __user *ubuf,
				  size_t count, loff_t *ppos)
{
	int woken;

	if (!worker_task)
		return -EINVAL;

	atomic_inc(&work_pending);

	/*
	 * wake_up_process() moves worker_task from TASK_INTERRUPTIBLE
	 * to TASK_RUNNING and enqueues it on a CPU runqueue.
	 * Returns 1 if the process was woken up, 0 if it was already running.
	 */
	woken = wake_up_process(worker_task);

	pr_info("kthread_demo: /proc write queued work (pending=%d), wake_up_process() returned %d",
		atomic_read(&work_pending), woken);

	return count;
}

static ssize_t proc_trigger_read(struct file *file, char __user *ubuf,
				 size_t count, loff_t *ppos)
{
	char msg[128];
	int len;

	if (*ppos > 0)
		return 0;

	len = scnprintf(msg, sizeof(msg),
			"jobs_completed=%d, work_pending=%d"
			"Write to /proc/%s to call wake_up_process()",
			atomic_read(&job_counter),
			atomic_read(&work_pending),
			PROC_FILENAME);

	if (copy_to_user(ubuf, msg, len))
		return -EFAULT;

	*ppos = len;
	return len;
}

static const struct proc_ops proc_trigger_ops = {
	.proc_read  = proc_trigger_read,
	.proc_write = proc_trigger_write,
};

static int __init kthread_demo_init(void)
{
	int woken;

	pr_info("kthread_demo: initializing module...");

	proc_entry = proc_create(PROC_FILENAME, 0666, NULL, &proc_trigger_ops);
	if (!proc_entry) {
		pr_err("kthread_demo: failed to create /proc/%s", PROC_FILENAME);
		return -ENOMEM;
	}

	/*
	 * kthread_create() creates the thread in TASK_UNINTERRUPTIBLE state.
	 * It will NOT run until wake_up_process() is called.
	 */
	worker_task = kthread_create(worker_thread_fn, NULL, "kdemo_worker");
	if (IS_ERR(worker_task)) {
		pr_err("kthread_demo: kthread_create() failed");
		proc_remove(proc_entry);
		return PTR_ERR(worker_task);
	}

	/* Queue an initial startup job and explicitly wake the new kthread */
	atomic_set(&work_pending, 1);
	woken = wake_up_process(worker_task);
	pr_info("kthread_demo: initial wake_up_process() returned %d", woken);

	return 0;
}

static void __exit kthread_demo_exit(void)
{
	pr_info("kthread_demo: unloading module...");

	if (proc_entry)
		proc_remove(proc_entry);

	if (worker_task) {
		/*
		 * kthread_stop() sets KTHREAD_SHOULD_STOP, internally calls
		 * wake_up_process(worker_task), and blocks until worker_thread_fn returns.
		 */
		int ret = kthread_stop(worker_task);
		pr_info("kthread_demo: kthread_stop() returned %d", ret);
	}

	pr_info("kthread_demo: module unloaded");
}

module_init(kthread_demo_init);
module_exit(kthread_demo_exit);
