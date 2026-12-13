/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Compatibility shims for pre-5.4 kernels (non-GKI builds).
 * Force-included by Kbuild, so every translation unit sees the same definitions.
 *
 * Helpers that vendor kernels may already backport (copy_to_kernel_nofault,
 * copy_from_user_nofault, strncpy_from_user_nofault, register_trace_prio_*) are
 * detected by Kbuild (see kernel/Kbuild) instead of guessed from the version:
 * overriding a static inline from the kernel headers breaks their definition.
 */
#ifndef __KSU_COMPAT_419_H
#define __KSU_COMPAT_419_H

#include <linux/version.h>
#include <linux/build_bug.h>
#include <linux/string.h>
#include <linux/uaccess.h>
#include <linux/sched/task.h>

/* 4.19 has no C11 static_assert() macro in <linux/build_bug.h>. */
#ifndef static_assert
#define static_assert(cond, ...) _Static_assert(cond, #cond)
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 4, 0)

/* CFI annotations were introduced with CONFIG_CFI_CLANG (5.x). */
#ifndef __nocfi
#define __nocfi
#endif

/* probe_kernel_write() is the pre-5.8 spelling of copy_to_kernel_nofault().
 * Skip the fallback when the tree already backported the helper. */
#if !defined(KSU_KERNEL_HAS_COPY_TO_KERNEL_NOFAULT) && !defined(copy_to_kernel_nofault)
#define copy_to_kernel_nofault(dst, src, size) probe_kernel_write((dst), (src), (size))
#endif

/* Symbol namespaces (MODULE_IMPORT_NS) do not exist before 5.4. */
#undef MODULE_IMPORT_NS
#define MODULE_IMPORT_NS(ns)

#endif /* < 5.4 */

#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 8, 0)
/* task_work_add() took a bool before the TWA_* flags were added. */
#ifndef TWA_RESUME
#define TWA_RESUME true
#endif
#endif /* < 5.8 */

#include <linux/mm.h>

/* strncpy_from_user_nofault() arrived in 5.8; emulate with pagefaults disabled. */
#if !defined(KSU_KERNEL_HAS_STRNCPY_NOFAULT) && !defined(strncpy_from_user_nofault)
static inline long __ksu_strncpy_from_user_nofault(char *dst, const void __user *src, long count)
{
    long ret;

    pagefault_disable();
    ret = strncpy_from_user(dst, src, count);
    pagefault_enable();
    return ret;
}
#define strncpy_from_user_nofault(dst, src, count) __ksu_strncpy_from_user_nofault((dst), (src), (count))
#endif

/* selinux_cred()/selinux_inode() helpers were added in 5.11, but Android and
 * vendor 4.19 trees often carry them already -- Kbuild detects that. */
#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 11, 0) && !defined(KSU_KERNEL_HAS_SELINUX_CRED)
#include <linux/cred.h>
struct task_security_struct;
static inline struct task_security_struct *ksu_selinux_cred(const struct cred *cred)
{
    return (struct task_security_struct *)cred->security;
}
#define selinux_cred(cred) ksu_selinux_cred(cred)
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 11, 0) && !defined(KSU_KERNEL_HAS_SELINUX_INODE)
struct inode_security_struct;
static inline struct inode_security_struct *ksu_selinux_inode_helper(const struct inode *inode)
{
    return (struct inode_security_struct *)inode->i_security;
}
#define selinux_inode(inode) ksu_selinux_inode_helper(inode)
#endif

/* User-space nofault copy helpers arrived in 5.8. */
#if !defined(KSU_KERNEL_HAS_USER_NOFAULT) && !defined(copy_from_user_nofault)
static inline long __ksu_copy_from_user_nofault(void *dst, const void __user *src, size_t size)
{
    long ret;

    pagefault_disable();
    ret = copy_from_user(dst, src, size);
    pagefault_enable();
    return ret ? -EFAULT : 0;
}

static inline long __ksu_copy_to_user_nofault(void __user *dst, const void *src, size_t size)
{
    long ret;

    pagefault_disable();
    ret = copy_to_user(dst, src, size);
    pagefault_enable();
    return ret ? -EFAULT : 0;
}
#define copy_from_user_nofault(dst, src, size) __ksu_copy_from_user_nofault((dst), (src), (size))
#define copy_to_user_nofault(dst, src, size) __ksu_copy_to_user_nofault((dst), (src), (size))
#endif

/* Implicit fallthrough statement used by newer code. */
#ifndef fallthrough
#define fallthrough do { } while (0)
#endif

#endif /* __KSU_COMPAT_419_H */
