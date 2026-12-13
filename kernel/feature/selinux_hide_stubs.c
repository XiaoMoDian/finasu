// SPDX-License-Identifier: GPL-2.0
/*
 * SELinux hiding needs struct selinux_policy and the 5.7+ policy accessors.
 * On older kernels the feature is compiled out and these stubs keep the rest
 * of the driver (boot events, SUSFS glue) linkable.
 */
#include <linux/errno.h>
#include <linux/types.h>

#include "feature/selinux_hide.h"

bool ksu_selinux_hide_enabled = false;
bool ksu_selinux_hide_running = false;

ssize_t my_write_context(struct file *file, char *buf, size_t size)
{
    return -EOPNOTSUPP;
}

ssize_t my_write_access(struct file *file, char *buf, size_t size)
{
    return -EOPNOTSUPP;
}

void ksu_selinux_hide_init(void) { }
void ksu_selinux_hide_exit(void) { }
void ksu_selinux_hide_drop_backup_if_unused(void) { }
void ksu_selinux_hide_handle_second_stage(void) { }
void ksu_selinux_hide_handle_post_fs_data(void) { }
