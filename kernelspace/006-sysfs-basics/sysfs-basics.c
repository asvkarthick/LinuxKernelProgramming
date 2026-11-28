#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/kobject.h>
#include <linux/sysfs.h>
#include <linux/string.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Kernel Lab Contributor");
MODULE_DESCRIPTION("Sysfs Attribute Control Lab");
MODULE_VERSION("1.0");

static int lab_value = 42; /* Default variable storage value */
static struct kobject *lab_kobj;

/* Show function executed on reading the sysfs target attribute */
static ssize_t lab_value_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf) {
    return sysfs_emit(buf, "%d", lab_value);
}

/* Store function executed on writing to the sysfs target attribute */
static ssize_t lab_value_store(struct kobject *kobj, struct kobj_attribute *attr, const char *buf, size_t count) {
    int ret;
    
    ret = kstrtoint(buf, 10, &lab_value);
    if (ret < 0)
        return ret;
        
    pr_info("sysfs_lab: Dynamically modified lab_value to %d", lab_value);
    return count;
}

/* Macro to generate our attribute struct named attr_lab_value */
static struct kobj_attribute lab_value_attribute = __ATTR(lab_value, 0664, lab_value_show, lab_value_store);

static int __init sysfs_lab_init(void) {
    int retval;

    /* Create a folder node dynamically beneath /sys/kernel/ */
    lab_kobj = kobject_create_and_add("my_lab_kobj", kernel_kobj);
    if (!lab_kobj)
        return -ENOMEM;

    /* Generate the attribute entry file inside that folder */
    retval = sysfs_create_file(lab_kobj, &lab_value_attribute.attr);
    if (retval) {
        kobject_put(lab_kobj);
        return retval;
    }

    pr_info("sysfs_lab: Mounted directory hierarchy under /sys/kernel/my_lab_kobj/lab_value");
    return 0;
}

static void __exit sysfs_lab_exit(void) {
    kobject_put(lab_kobj); // Automatically handles removing attributes associated with this kobject
    pr_info("sysfs_lab: Unmounted sysfs hierarchy");
}

module_init(sysfs_lab_init);
module_exit(sysfs_lab_exit);
