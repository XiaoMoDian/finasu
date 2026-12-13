// SPDX-License-Identifier: GPL-2.0
/*
 * Pre-5.7 SELinux has no struct selinux_policy: policy injection cannot be
 * implemented against those kernels, so the rule loader is replaced by stubs.
 * Everything else (domain checks, cred transitions) lives in selinux.c.
 */
#include <linux/errno.h>
#include <linux/types.h>

#include "selinux.h"

void apply_kernelsu_rules(void)
{
    pr_info("kernelsu: SELinux policy injection is unsupported on this kernel\n");
}

int handle_sepolicy(void __user *user_data, u64 data_len)
{
    return -EOPNOTSUPP;
}
