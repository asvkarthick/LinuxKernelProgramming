#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/kobject.h>
#include <linux/sysfs.h>
#include <linux/string.h>
#include <linux/mutex.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Kernel Engineer");
MODULE_DESCRIPTION("High Performance sysfs_notify Event Bus Lab");
MODULE_VERSION("1.0");

#define MAX_BUFFER_SIZE 256

static struct kobject *demo_kobj;
static char event_buffer[MAX_BUFFER_SIZE] = "initial_state";
static DEFINE_MUTEX(buffer_lock);

/* sysfs Show Operations Handler */
static ssize_t event_node_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
{
    ssize_t rc;
    
    mutex_lock(&buffer_lock);
    rc = sprintf(buf, "%s\n", event_buffer);
    mutex_unlock(&buffer_lock);
    
    return rc;
}

/* sysfs Store Operations Handler with Automated sysfs_notify Notification Broadcast */
static ssize_t event_node_store(struct kobject *kobj, struct kobj_attribute *attr, const char *buf, size_t count)
{
    size_t copy_len;

    if (count == 0 || count >= MAX_BUFFER_SIZE)
        return -EINVAL;

    mutex_lock(&buffer_lock);
    
    /* Clean and copy safe bounds data */
    copy_len = count;
    if (buf[count - 1] == '\n')
        copy_len--;

    memcpy(event_buffer, buf, copy_len);
    event_buffer[copy_len] = '\0';
    
    printk(KERN_INFO "sysfs_notify_demo: Buffer written: \"%s\"\n", event_buffer);
    mutex_unlock(&buffer_lock);

    /* Trigger asynchronous notification layer down the VFS tree queue map */
    /* Arguments: 1. target kobject reference, 2. sub-directory tracking path (NULL for self), 3. attribute name */
    sysfs_notify(demo_kobj, NULL, attr->attr.name);
    
    printk(KERN_INFO "sysfs_notify_demo: Broadcast notification sent via sysfs_notify().\n");

    return count;
}

/* Create the read/write attribute macro maps */
static struct kobj_attribute alert_attribute = __ATTR(event_node, 0664, event_node_show, event_node_store);

static int __init notify_demo_init(void)
{
    int result;

    printk(KERN_INFO "sysfs_notify_demo: Launching registration pipelines...\n");

    /* Create target custom directory under /sys/kernel/ */
    demo_kobj = kobject_create_and_add("notify_demo", kernel_kobj);
    if (!demo_kobj) {
        printk(KERN_ERR "sysfs_notify_demo: Failed to inject custom kobject node under /sys/kernel.\n");
        return -ENOMEM;
    }

    /* Instantiate target interactive tracking event file inside directory */
    result = sysfs_create_file(demo_kobj, &alert_attribute.attr);
    if (result) {
        printk(KERN_ERR "sysfs_notify_demo: Failed to write attribute node file entries.\n");
        kobject_put(demo_kobj);
        return result;
    }

    printk(KERN_INFO "sysfs_notify_demo: Lab initialized successfully at /sys/kernel/notify_demo/event_node\n");
    return 0;
}

static void __exit notify_demo_exit(void)
{
    printk(KERN_INFO "sysfs_notify_demo: Cleaning and tearing down target nodes...\n");
    sysfs_remove_file(demo_kobj, &alert_attribute.attr);
    kobject_put(demo_kobj);
    printk(KERN_INFO "sysfs_notify_demo: Module unloaded completely.\n");
}

module_init(notify_demo_init);
module_exit(notify_demo_exit);
