#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/uaccess.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Kernel Lab Contributor");
MODULE_DESCRIPTION("Procfs Read/Write Interface Lab");
MODULE_VERSION("1.0");

#define PROC_NAME "lab_buffer"
#define MAX_BUFFER_SIZE 256

static char kernel_data_buffer[MAX_BUFFER_SIZE] = "Initial Core Data";
static size_t data_len = 18;

/* Executed when the user reads from /proc/lab_buffer */
static int lab_proc_show(struct seq_file *m, void *v) {
    seq_printf(m, "%s", kernel_data_buffer);
    return 0;
}

static int lab_proc_open(struct inode *inode, struct file *file) {
    return single_open(file, lab_proc_show, NULL);
}

/* Executed when the user writes to /proc/lab_buffer */
static ssize_t lab_proc_write(struct file *file, const char __user *buffer, size_t count, loff_t *pos) {
    if (count > MAX_BUFFER_SIZE - 1)
        count = MAX_BUFFER_SIZE - 1;

    if (copy_from_user(kernel_data_buffer, buffer, count)) {
        return -EFAULT;
    }

    data_len = count;
    kernel_data_buffer[data_len] = '\0'; // Guarantee null termination
    
    // pr_info("proc_lab: Written %f bytes: %s", (float)data_len, kernel_data_buffer);
    pr_info("proc_lab: Written %ld bytes: %s\n", data_len, kernel_data_buffer);
    return count;
}

static const struct proc_ops lab_proc_fops = {
    .proc_open    = lab_proc_open,
    .proc_read    = seq_read,
    .proc_write   = lab_proc_write,
    .proc_lseek   = seq_lseek,
    .proc_release = single_release,
};

static int __init proc_lab_init(void) {
    struct proc_dir_entry *entry;
    
    entry = proc_create(PROC_NAME, 0666, NULL, &lab_proc_fops);
    if (!entry) {
        pr_err("proc_lab: Failed to generate /proc/%s", PROC_NAME);
        return -ENOMEM;
    }
    pr_info("proc_lab: Registered /proc/%s successfully", PROC_NAME);
    return 0;
}

static void __exit proc_lab_exit(void) {
    remove_proc_entry(PROC_NAME, NULL);
    pr_info("proc_lab: Cleared /proc/%s node", PROC_NAME);
}

module_init(proc_lab_init);
module_exit(proc_lab_exit);
