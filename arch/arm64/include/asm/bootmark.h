/* SPDX-License-Identifier: GPL-2.0 */
/*
 * BISECT 2026-11-19: boot progress markers and EL1 exception record on the
 * el3rt postmortem page (PA 0x9F00F000 -> linear VA 0xffff80009f00xxxx).
 * Every store is followed by "dc civac" so the line reaches the point of
 * coherence (DRAM) and survives the WDT warm reset; read back post-fire
 * with "fastboot oem debug readl 0x9f00f..." from lk2nd.
 *
 * Slots (PA):
 *   0x9F00F340  u64[5] first EL1 sync/serror record: flag,esr,elr,far,spsr
 *   0x9F00F508  u32    C-side progress mark (latest id wins)
 */
#ifndef _ASM_ARM64_BOOTMARK_H
#define _ASM_ARM64_BOOTMARK_H

#include <linux/types.h>

#define BOOTMARK_BASE_VA	0xffff80009f00f000UL
#define BOOTMARK_EXC_VA		(BOOTMARK_BASE_VA + 0x340)
#define BOOTMARK_CMARK_VA	(BOOTMARK_BASE_VA + 0x508)
#define BOOTMARK_EXC_FLAG	0xE1

static inline void bootmark_clean(volatile void *addr)
{
	asm volatile("dc civac, %0" : : "r"(addr) : "memory");
}

static inline void boot_mark(u32 id)
{
	volatile u32 *p = (volatile u32 *)BOOTMARK_CMARK_VA;

	*p = id;
	bootmark_clean(p);
}

#endif /* _ASM_ARM64_BOOTMARK_H */
