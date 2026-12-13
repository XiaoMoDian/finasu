/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Boot-time switches for bisecting 4.19 port problems from the kernel command
 * line, e.g. "ksu.hooks=0 ksu.hide=0 ksu.rules=0 ksu.susfs=0".
 * All subsystems are enabled by default.
 */
#ifndef __KSU_DBG_H
#define __KSU_DBG_H

extern int ksu_dbg_disabled;
extern int ksu_dbg_hooks;
extern int ksu_dbg_hide;
extern int ksu_dbg_rules;
extern int ksu_dbg_susfs;

#endif
