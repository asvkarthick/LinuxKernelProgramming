#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/slab.h>
#include <asm/io.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Kernel Lab Specialist");
MODULE_DESCRIPTION("Module 1: Slab/Slub kmalloc & Addressing Diagnostics");

static char *kmalloc_buffer;

static int __init kmalloc_lab_init(void) {
    phys_addr_t phys_addr;
    size_t alloc_size = 1024; /* 1 KB allocation */

    pr_info("[mem_lab_kmalloc] Loading kmalloc testing engine...\n");

    /* Allocate physically contiguous kernel memory with GFP_KERNEL (blocking allowed) */
    kmalloc_buffer = kmalloc(alloc_size, GFP_KERNEL);
    if (!kmalloc_buffer) {
        pr_err("[mem_lab_kmalloc] kmalloc allocation failed!\n");
        return -ENOMEM;
    }

    /* Fill buffer with mock test values */
    snprintf(kmalloc_buffer, alloc_size, "Data safely embedded in lowmem zone.");

    /* Convert the virtual pointer back to its real underlying physical layout mapping */
    phys_addr = virt_to_phys(kmalloc_buffer);

    pr_info("[mem_lab_kmalloc] kmalloc buffer payload: \"%s\"\n", kmalloc_buffer);
    pr_info("[mem_lab_kmalloc] Kernel Virtual Address (kvirt): 0x%px\n", kmalloc_buffer);
    pr_info("[mem_lab_kmalloc] Converted Physical Address (phys): 0x%llx\n", (unsigned long long)phys_addr);

    return 0;
}

static void __exit kmalloc_lab_exit(void) {
    if (kmalloc_buffer) {
        kfree(kmalloc_buffer);
        pr_info("[mem_lab_kmalloc] kmalloc buffer safely reclaimed.\n");
    }
    pr_info("[mem_lab_kmalloc] Module unloaded.\n");
}

module_init(kmalloc_lab_init);
module_exit(kmalloc_lab_exit);
