#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/namei.h>
#include <linux/slab.h>

#include "ctree.h"
#include "fs.h"

static char *mnt_path = "/mnt/btrfs_test";
module_param(mnt_path, charp, 0444);
MODULE_PARM_DESC(mnt_path, "Path to a mounted Btrfs filesystem");

static int __init btrfs_path_demo_init(void)
{
    struct path sys_path;
    struct btrfs_fs_info *fs_info;
    struct btrfs_path *bpath;
    struct btrfs_key key;
    int ret;

    pr_info("btrfs_demo: Loading module, inspecting %s\n", mnt_path);

    /* Resolve the mount point to get the super block */
    ret = kern_path(mnt_path, LOOKUP_FOLLOW, &sys_path);
    if (ret) {
        pr_err("btrfs_demo: Failed to find path %s (err=%d)\n", mnt_path, ret);
        return ret;
    }
    pr_info("btrfs_demo: s_magic: %x\n", (unsigned int)(sys_path.dentry->d_sb->s_magic));
    pr_info("btrfs_demo: BTRFS_SUPER_MAGIC: %x\n", BTRFS_SUPER_MAGIC);

    if (sys_path.dentry->d_sb->s_magic != BTRFS_SUPER_MAGIC) {
        pr_err("btrfs_demo: %s is not a Btrfs filesystem!\n", mnt_path);
        path_put(&sys_path);
        return -EINVAL;
    }

    /* Extract btrfs_fs_info from super_block->s_fs_info */
    fs_info = sys_path.dentry->d_sb->s_fs_info;

    /* Allocate btrfs_path */
    bpath = kzalloc(sizeof(*bpath), GFP_KERNEL);
    if (!bpath) {
        path_put(&sys_path);
        return -ENOMEM;
    }

    /* First B-tree search on the chunk root */
    key.objectid = BTRFS_FIRST_CHUNK_TREE_OBJECTID;
    key.type = BTRFS_CHUNK_ITEM_KEY;
    key.offset = 0;

    ret = btrfs_search_slot(NULL, fs_info->chunk_root, &key, bpath, 0, 0);
    if (ret >= 0 && bpath->nodes[0]) {
        pr_info("btrfs_demo: Search 1 done (ret=%d), leaf start=%llu, slot=%d\n",
                ret, bpath->nodes[0]->start, bpath->slots[0]);
    }

    /* Release locks and extent buffer references held in bpath
     * After this call, bpath->nodes[0] and bpath->locks[] are cleared,
     * making bpath safe to reuse for a completely new search
     */
    btrfs_release_path(bpath);
    pr_info("btrfs_demo: Called btrfs_release_path(). nodes[0] is now %p\n",
            bpath->nodes[0]);

    /* Second B-tree search reusing the exact same path */
    key.offset = (u64)-1;
    ret = btrfs_search_slot(NULL, fs_info->chunk_root, &key, bpath, 0, 0);
    if (ret >= 0 && bpath->nodes[0]) {
        pr_info("btrfs_demo: Search 2 done (ret=%d), leaf start=%llu, slot=%d\n",
                ret, bpath->nodes[0]->start, bpath->slots[0]);
    }

    /* Release path again before freeing memory */
    btrfs_release_path(bpath);
    kfree(bpath);
    path_put(&sys_path);

    return 0;
}

static void __exit btrfs_path_demo_exit(void)
{
    pr_info("btrfs_demo: Module unloaded!\n");
}

module_init(btrfs_path_demo_init);
module_exit(btrfs_path_demo_exit);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Demo of btrfs release path()");
