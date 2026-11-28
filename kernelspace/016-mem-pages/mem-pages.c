#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/gfp.h>
#include <linux/mm.h>
#include <asm/io.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Kernel Lab Specialist");
MODULE_DESCRIPTION("Module 2: Low-Level Buddy System Page Allocation");

static struct page *my_pages;
static unsigned int alloc_order = 2; /* 2^2 = 4 pages, meaning 16 KB total block size */

static int __init pages_lab_init(void) {
    void *virt_addr;
    phys_addr_t phys_addr;

    pr_info("[mem_lab_pages] Requesting 4 contiguous physical pages (Order 2)...\n");

    /* Grab page structures from the default kernel allocation zone */
    my_pages = alloc_pages(GFP_KERNEL, alloc_order);
    if (!my_pages) {
        pr_err("[mem_lab_pages] alloc_pages failed!\n");
        return -ENOMEM;
    }

    /* Translate the abstract tracker page struct over to a standard usable virtual address space mapping */
    virt_addr = page_address(my_pages);
    phys_addr = page_to_phys(my_pages);

    pr_info("[mem_lab_pages] Tracking 'struct page' address head: 0x%px\n", my_pages);
    pr_info("[mem_lab_pages] Kernel Accessible Virtual Mapping:    0x%px\n", virt_addr);
    pr_info("[mem_lab_pages] Real Hardware Base Physical Mapping:  0x%llx\n", (unsigned long long)phys_addr);

    return 0;
}

static void __exit pages_lab_exit(void) {
    if (my_pages) {
        /* Reclaim the exact amount of frames allocated */
        __free_pages(my_pages, alloc_order);
        pr_info("[mem_lab_pages] Core page frames unlinked and returned to buddy pool.\n");
    }
    pr_info("[mem_lab_pages] Module unloaded.\n");
}

module_init(pages_lab_init);
module_exit(pages_lab_exit);
