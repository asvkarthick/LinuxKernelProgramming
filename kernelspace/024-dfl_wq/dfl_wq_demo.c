#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/version.h>
#include <linux/workqueue.h>
#include <linux/delay.h>
#include <linux/smp.h>
#include <linux/sched.h>

/* system_dfl_wq was introduced in Linux 6.18 (commit 128ea9f6ccfb) */
#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0)
#define system_dfl_wq system_unbound_wq
#endif

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Kernel Developer");
MODULE_DESCRIPTION("Simple Linux Kernel Module demonstrating system_dfl_wq");
MODULE_VERSION("1.0");

struct demo_ctx {
	struct work_struct immediate_work;
	struct delayed_work delayed_work;
	int run_count;
};

static struct demo_ctx *g_ctx;

/* Immediate work handler executed on an unbound kworker from system_dfl_wq */
static void immediate_work_handler(struct work_struct *work)
{
	struct demo_ctx *ctx = container_of(work, struct demo_ctx, immediate_work);

	pr_info("dfl_wq_demo: [immediate_work] running on CPU %d | comm=%s | pid=%d\n",
		raw_smp_processor_id(), current->comm, current->pid);

	/* Process context allows sleeping */
	msleep(100);
	ctx->run_count++;

	pr_info("dfl_wq_demo: [immediate_work] finished (run_count=%d)\n",
		ctx->run_count);
}

/* Delayed work handler executed on system_dfl_wq */
static void delayed_work_handler(struct work_struct *work)
{
	struct delayed_work *dwork = to_delayed_work(work);
	struct demo_ctx *ctx = container_of(dwork, struct demo_ctx, delayed_work);

	pr_info("dfl_wq_demo: [delayed_work] running on CPU %d | comm=%s | pid=%d\n",
		raw_smp_processor_id(), current->comm, current->pid);

	ctx->run_count++;
	pr_info("dfl_wq_demo: [delayed_work] finished (run_count=%d)\n",
		ctx->run_count);
}

static int __init dfl_wq_demo_init(void)
{
	pr_info("dfl_wq_demo: initializing module on CPU %d\n",
		raw_smp_processor_id());

	g_ctx = kzalloc(sizeof(*g_ctx), GFP_KERNEL);
	if (!g_ctx)
		return -ENOMEM;

	/* Initialize work items */
	INIT_WORK(&g_ctx->immediate_work, immediate_work_handler);
	INIT_DELAYED_WORK(&g_ctx->delayed_work, delayed_work_handler);

	/* Queue immediate work onto the system default unbound workqueue */
	if (!queue_work(system_dfl_wq, &g_ctx->immediate_work))
		pr_warn("dfl_wq_demo: immediate_work was already queued\n");

	/* Queue delayed work (executes after 2 seconds) onto system_dfl_wq */
	queue_delayed_work(system_dfl_wq, &g_ctx->delayed_work, msecs_to_jiffies(2000));

	pr_info("dfl_wq_demo: work items queued to system_dfl_wq\n");
	return 0;
}

static void __exit dfl_wq_demo_exit(void)
{
	pr_info("dfl_wq_demo: unloading module, cancelling/flushing work...\n");

	/* Ensure all work items complete or are cancelled before freeing memory */
	cancel_work_sync(&g_ctx->immediate_work);
	cancel_delayed_work_sync(&g_ctx->delayed_work);

	pr_info("dfl_wq_demo: total completed work items = %d\n", g_ctx->run_count);
	kfree(g_ctx);
	pr_info("dfl_wq_demo: module unloaded cleanly\n");
}

module_init(dfl_wq_demo_init);
module_exit(dfl_wq_demo_exit);

