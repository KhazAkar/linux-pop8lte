/* SPDX-License-Identifier: GPL-2.0 */
/*
 * BISECT 2026-11-19: boot progress markers and EL1 exception record.
 *
 * C-side marks live in .data globals (always mapped, no hand-computed
 * VAs - fire42 faulted because the el3rt page was no-map and thus not in
 * the linear map; the kernel resolves its own addresses here). Every
 * store is followed by "dc civac" so the line reaches the point of
 * coherence (DRAM) and survives the WDT warm reset. Read back post-fire
 * from lk2nd via "fastboot oem debug readl" at PA = VA - PAGE_OFFSET
 * (resolve the VA with nm vmlinux; PAGE_OFFSET = 0xffff800000000000).
 *
 * Pre-MMU asm MARKs (head.S) keep using PA 0x9F00F500 through the init
 * idmap; do not mix the two channels.
 */
#ifndef _ASM_ARM64_BOOTMARK_H
#define _ASM_ARM64_BOOTMARK_H

#include <linux/types.h>

#define BOOTMARK_EXC_FLAG	0xE1	/* first EL1 sync exception */
#define BOOTMARK_EXC_IRQ	0xE2	/* first EL1 IRQ entry */
#define BOOTMARK_EXC_SERR	0xE3	/* first EL1 SError */

/* Exception ring: every EL1 exception appends {flag, esr, elr, far, spsr,
 * hppir} (6 u64), up to BOOTMARK_RING_MAX records. hppir is GICC_HPPIR
 * (non-acking) sampled on IRQ entries - it names the INTID that stormed.
 * fire49: first IRQ after local_irq_enable never returned (ELR pinned at
 * the 0xC6 store), so the hang is inside gic_handle_irq's do-while; the
 * ring tells whether it stormed on one INTID or faulted mid-handler. */
#define BOOTMARK_RING_MAX	8
#define BOOTMARK_RING_STRIDE	6
#define GICC_HPPIR_PA		0x0B002018UL	/* GICv2 cpu iface (DT reg 0x0b002000) + 0x18 */

extern volatile u32 bootmark_last;	/* latest C-side progress mark id */
extern volatile u64 bootmark_exc[5];	/* flag, esr_el1, elr_el1, far_el1, spsr_el1 */
extern volatile u64 bootmark_ring[BOOTMARK_RING_MAX * BOOTMARK_RING_STRIDE];
extern volatile u32 bootmark_ring_head;

static inline void bootmark_clean(volatile void *addr)
{
	asm volatile("dc civac, %0" : : "r"(addr) : "memory");
}

static inline void boot_mark(u32 id)
{
	bootmark_last = id;
	bootmark_clean(&bootmark_last);
}

#endif /* _ASM_ARM64_BOOTMARK_H */
