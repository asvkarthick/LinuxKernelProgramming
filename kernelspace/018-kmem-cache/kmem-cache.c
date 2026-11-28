#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/slab.h>
#include <linux/jiffies.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Kernel Lab Specialist");
MODULE_DESCRIPTION("Advanced Custom Slab Cache Allocation Lab");

/* Custom structural layout to handle in our private cache slice pool */
struct device_descriptor {
    int device_id;
    char active_state;
    unsigned long timestamp;
};

static struct kmem_cache *descriptor_cachep = NULL;
static struct device_descriptor *obj_ptr1 = NULL;
static struct device_descriptor *obj_ptr2 = NULL;

/* Object Constructor: Invoked automatically when the cache carves out new backing pages */
static void descriptor_ctor(void *addr) {
    struct device_descriptor *desc = (struct device_descriptor *)addr;
    pr_info("[slab_lab] Constructor triggered at virtual address: 0x%px\n", addr);
    desc->device_id = -1;
    desc->active_state = 'I'; /* 'I' for Initialized/Idle */
    desc->timestamp = jiffies;
}

static int __init slab_lab_init(void) {
    pr_info("[slab_lab] Loading Custom Slab Cache Module...\n");

    /* Create the specialized cache pool layout */
    descriptor_cachep = kmem_cache_create(
        "lab_device_descriptor",         /* Globally unique cache identifier name */
        sizeof(struct device_descriptor),/* True size of each singular object element */
        0,                               /* Required alignment byte rules (0 defaults to system standard) */
        SLAB_HWCACHE_ALIGN,              /* Align objects matching hardware CPU L1 cache lines */
        descriptor_ctor                  /* Custom constructor callback handler pointer */
    );

    if (!descriptor_cachep) {
        pr_err("[slab_lab] Failed to generate custom kmem_cache pool!\n");
        return -ENOMEM;
    }

    pr_info("[slab_lab] Cache created successfully. Requesting allocation slices...\n");

    /* Allocate object slots from our dedicated custom pool */
    obj_ptr1 = kmem_cache_alloc(descriptor_cachep, GFP_KERNEL);
    obj_ptr2 = kmem_cache_alloc(descriptor_cachep, GFP_KERNEL);

    if (!obj_ptr1 || !obj_ptr2) {
        pr_err("[slab_lab] Object slot token allocations failed!\n");
        if (obj_ptr1) kmem_cache_free(descriptor_cachep, obj_ptr1);
        kmem_cache_destroy(descriptor_cachep);
        return -ENOMEM;
    }

    /* Verify constructor formatting before manually customizing payload parameters */
    pr_info("[slab_lab] Obj1 Pre-set: ID=%d, State='%c', Timestamp=%lu\n", 
            obj_ptr1->device_id, obj_ptr1->active_state, obj_ptr1->timestamp);

    /* Populate data metrics */
    obj_ptr1->device_id = 101;
    obj_ptr1->active_state = 'A'; /* Active */

    obj_ptr2->device_id = 102;
    obj_ptr2->active_state = 'R'; /* Ready */

    pr_info("[slab_lab] Obj1 Modified: ID=%d, State='%c', Address=0x%px\n", 
            obj_ptr1->device_id, obj_ptr1->active_state, obj_ptr1);
    pr_info("[slab_lab] Obj2 Modified: ID=%d, State='%c', Address=0x%px\n", 
            obj_ptr2->device_id, obj_ptr2->active_state, obj_ptr2);

    return 0;
}

static void __exit slab_lab_exit(void) {
    pr_info("[slab_lab] Reclaiming memory artifacts...\n");

    /* Return allocated slots to our cache pool */
    if (obj_ptr1) kmem_cache_free(descriptor_cachep, obj_ptr1);
    if (obj_ptr2) kmem_cache_free(descriptor_cachep, obj_ptr2);

    /* Erase the global cache pool registry tracking signature completely */
    if (descriptor_cachep) {
        kmem_cache_destroy(descriptor_cachep);
        pr_info("[slab_lab] kmem_cache container destroyed cleanly.\n");
    }
    pr_info("[slab_lab] Module unloaded.\n");
}

module_init(slab_lab_init);
module_exit(slab_lab_exit);
