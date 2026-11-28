#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/slab.h>
#include <linux/jiffies.h>
#include <linux/proc_fs.h>
#include <linux/uaccess.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Kernel Lab Specialist");
MODULE_DESCRIPTION("Slab Allocator Module with procfs Userspace Bridge");

struct device_descriptor {
    int device_id;
    char active_state;
    unsigned long timestamp;
};

static struct kmem_cache *descriptor_cachep = NULL;
static struct device_descriptor *obj_ptr1 = NULL;
static struct device_descriptor *obj_ptr2 = NULL;
static struct proc_dir_entry *proc_entry = NULL;

static void descriptor_ctor(void *addr) {
    struct device_descriptor *desc = (struct device_descriptor *)addr;
    desc->device_id = -1;
    desc->active_state = 'I';
    desc->timestamp = jiffies;
}

/* Callback fired when userspace reads /proc/slab_lab_trigger */
static ssize_t slab_proc_read(struct file *file, char __user *user_buf, size_t count, loff_t *ppos) {
    char buffer[256];
    int len;

    if (*ppos > 0) return 0; /* EOF */

    /* Format a tracking snapshot of live objects in the custom cache pool */
    len = snprintf(buffer, sizeof(buffer),
                   "=== live slab objects validation snapshot ===\n"
                   "Obj1 [Addr: 0x%px] -> ID: %d, State: %c, Created Jiffies: %lu\n"
                   "Obj2 [Addr: 0x%px] -> ID: %d, State: %c, Created Jiffies: %lu\n",
                   obj_ptr1, obj_ptr1->device_id, obj_ptr1->active_state, obj_ptr1->timestamp,
                   obj_ptr2, obj_ptr2->device_id, obj_ptr2->active_state, obj_ptr2->timestamp);

    if (copy_to_user(user_buf, buffer, len)) {
        return -EFAULT;
    }

    *ppos += len;
    return len;
}

static const struct proc_ops slab_proc_ops = {
    .proc_read = slab_proc_read,
};

static int __init slab_lab_init(void) {
    descriptor_cachep = kmem_cache_create("lab_device_descriptor", sizeof(struct device_descriptor), 0, SLAB_HWCACHE_ALIGN, descriptor_ctor);
    if (!descriptor_cachep) return -ENOMEM;

    obj_ptr1 = kmem_cache_alloc(descriptor_cachep, GFP_KERNEL);
    obj_ptr2 = kmem_cache_alloc(descriptor_cachep, GFP_KERNEL);

    if (!obj_ptr1 || !obj_ptr2) {
        if (obj_ptr1) kmem_cache_free(descriptor_cachep, obj_ptr1);
        kmem_cache_destroy(descriptor_cachep);
        return -ENOMEM;
    }

    obj_ptr1->device_id = 101; obj_ptr1->active_state = 'A';
    obj_ptr2->device_id = 102; obj_ptr2->active_state = 'R';

    /* Generate our procfs communication node entry */
    proc_entry = proc_create("slab_lab_trigger", 0444, NULL, &slab_proc_ops);
    if (!proc_entry) {
        kmem_cache_free(descriptor_cachep, obj_ptr1);
        kmem_cache_free(descriptor_cachep, obj_ptr2);
        kmem_cache_destroy(descriptor_cachep);
        return -ENOMEM;
    }

    pr_info("[slab_lab] Module and procfs control node initialized.\n");
    return 0;
}

static void __exit slab_lab_exit(void) {
    if (proc_entry) proc_remove(proc_entry);
    if (obj_ptr1) kmem_cache_free(descriptor_cachep, obj_ptr1);
    if (obj_ptr2) kmem_cache_free(descriptor_cachep, obj_ptr2);
    if (descriptor_cachep) kmem_cache_destroy(descriptor_cachep);
    pr_info("[slab_lab] Module cleaned up cleanly.\n");
}

module_init(slab_lab_init);
module_exit(slab_lab_exit);
