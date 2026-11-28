#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/vmalloc.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Kernel Lab Specialist");
MODULE_DESCRIPTION("Module 3: Non-Contiguous Virtual Memory Allocations");

static char *vmalloc_buffer;

static int __init vmalloc_lab_init(void) {
    size_t target_size = 1024 * 1024; /* Allocate exactly 1 Megabyte of memory space */

    pr_info("[mem_lab_vmalloc] Allocation request starting for 1MB via vmalloc...\n");

    vmalloc_buffer = vmalloc(target_size);
    if (!vmalloc_buffer) {
        pr_err("[mem_lab_vmalloc] vmalloc failed!\n");
        return -ENOMEM;
    }

    /* Write data into the first and last areas of the large virtual window to confirm stability */
    vmalloc_buffer[0] = 'H';
    vmalloc_buffer[target_size - 1] = 'Z';

    pr_info("[mem_lab_vmalloc] vmalloc boundary verified.\n");
    pr_info("[mem_lab_vmalloc] Contiguous Virtual Pointer: 0x%px\n", vmalloc_buffer);
    
    /* CRITICAL WARNING NOTE: 
     * You cannot execute virt_to_phys() on a vmalloc address string layout! 
     * Since underlying pages are arbitrary and non-contiguous, there is no single physical offset linear translation.
     */

    return 0;
}

static void __exit vmalloc_lab_exit(void) {
    if (vmalloc_buffer) {
        vfree(vmalloc_buffer);
        pr_info("[mem_lab_vmalloc] 1MB virtual buffer wiped and unmapped safely.\n");
    }
    pr_info("[mem_lab_vmalloc] Module unloaded.\n");
}

module_init(vmalloc_lab_init);
module_exit(vmalloc_lab_exit);
