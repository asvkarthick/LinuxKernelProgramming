#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Developer");
MODULE_DESCRIPTION("A simple test driver for QEMU");

static int __init my_driver_init(void) {
    printk(KERN_INFO "My Driver: Loaded successfully into the kernel!\n");
    return 0;
}

static void __exit my_driver_exit(void) {
    printk(KERN_INFO "My Driver: Unloaded successfully!\n");
}

module_init(my_driver_init);
module_exit(my_driver_exit);
