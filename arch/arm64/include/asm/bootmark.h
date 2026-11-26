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
#include <linux/printk.h>

#define BOOTMARK_EXC_FLAG	0xE1	/* first EL1 sync exception */
#define BOOTMARK_EXC_IRQ	0xE2	/* first EL1 IRQ entry */
#define BOOTMARK_EXC_SERR	0xE3	/* first EL1 SError */

/* Exception ring: every EL1 exception appends {flag, esr, elr, far, spsr,
 * rsvd} (6 u64), up to BOOTMARK_RING_MAX records. fire49: first IRQ after
 * local_irq_enable never returned (ELR pinned at the 0xC6 store), so the
 * hang is inside gic_handle_irq's do-while; the ring tells whether the
 * handler faulted mid-way. NB: the INTID is recorded separately in
 * bootmark_irqnr by gic_handle_irq itself - fire50 showed a raw PA read
 * of GICC_HPPIR from the noinstr recorder faults (MMIO is not in the
 * linear map; FAR=0x0b002018, ESR=0x96000004), so do not touch MMIO there. */
#define BOOTMARK_RING_MAX	8
#define BOOTMARK_RING_STRIDE	6

extern volatile u32 bootmark_last;	/* latest C-side progress mark id */
extern volatile u64 bootmark_exc[5];	/* flag, esr_el1, elr_el1, far_el1, spsr_el1 */
extern volatile u64 bootmark_ring[BOOTMARK_RING_MAX * BOOTMARK_RING_STRIDE];
extern volatile u32 bootmark_ring_head;
extern volatile u32 bootmark_irqnr;	/* last INTID read from GICC_IAR in gic_handle_irq */
extern volatile u32 bootmark_irq_cnt;	/* GICC_IAR reads in gic_handle_irq (storm = huge) */
extern volatile u32 bootmark_irq_done;	/* el1h_64_irq_handler completions */
extern volatile u32 bootmark_irq_stage;	/* 1 = IRQ handler entered, 2 = returned */
extern volatile u32 bootmark_irq_log[16];	/* ring of IAR irqnrs */
extern volatile u32 bootmark_irq_real[32]; /* last real INTIDs: cpu<<16 | irqnr */
extern volatile u32 bootmark_irq_real_cnt;
extern volatile u32 bootmark_irq_first_real; /* gic entries whose first IAR was a real INTID */
extern volatile u32 bootmark_irq_first_spur; /* gic entries whose first IAR was >=1020 */
extern volatile u32 bootmark_timer_cnt;	/* arch-timer IRQ handler invocations (0 = tick dead) */
extern volatile u32 bootmark_timer_irq;	/* hwirq of the arch-timer event PPI/SPI in use */
extern volatile u32 secondary_mark;	/* fire82: secondary-CPU progress: 0xa1 = secondary_startup entry, 0xa2 = post-MMU __secondary_switched, 0xa3 = secondary_start_kernel */
extern volatile u32 secondary_stages[4];	/* fire85: per-cpu secondary_start_kernel stage slots (smp.c SEC_STAGE) */

/* Durable wire channel: boot_mark also bit-bangs "Mxx" on gpio4 (the
 * DSLogic ch2 line) via TLMM, timed off CNTPCT_EL0. The sigrok capture is
 * host-side, so it survives the WDT bite unlike DRAM marks (fire53/54:
 * .data lines past a point die dirty in L2; civac only reaches PoC=L2).
 * TLMM pages are ioremapped in setup_arch; NULL until then. */
extern volatile u32 *bootmark_tlmm_cfg;
extern volatile u32 *bootmark_tlmm_inout;
extern volatile u32 *bootmark_out_set;
extern volatile u32 *bootmark_out_clr;
extern int bootmark_bb_enabled;
void bootmark_bb(u32 id);

/* iommu-attach ablation marks (lode/architecture/iommu-handoff-path.md
 * M2-M5): value slots for the SMMU ctx-bank attach chain, written from
 * qcom_iommu.c then cleaned so they reach DRAM before a WDT reset. The
 * readback pair is the NS-ownership verdict (ttbr0_r != ttbr0_w means
 * the ctx bank is still secure-owned -> attach routes real traffic to a
 * secure ctx -> the pi84 reset). */
extern volatile u32 bootmark_iommu_seq;		/* stage code */
extern volatile u32 bootmark_iommu_sid;		/* fwspec->ids[i] (ctx sid) */
extern volatile u32 bootmark_iommu_asid;	/* ctx->asid */
extern volatile u32 bootmark_iommu_sec_id;	/* qcom_iommu->sec_id */
extern volatile u32 bootmark_iommu_scm_ret;	/* restore_sec_cfg ret */
extern volatile u64 bootmark_iommu_ttbr0_w;	/* TTBR0 written */
extern volatile u64 bootmark_iommu_ttbr0_r;	/* TTBR0 readback */
extern volatile u32 bootmark_iommu_sctlr_w;	/* SCTLR written */
extern volatile u32 bootmark_iommu_sctlr_r;	/* SCTLR readback */
extern volatile u32 bootmark_iommu_verdict;	/* 0?,1 ns,2 sec,3 fault */

/* initcall-window wedge marks (PLAN-2026-11-22-001 P1): the ~5.6s
 * do_initcalls race resets mid-initcall with no last line. Recording fn
 * before each call names the blocking initcall postmortem (driver,
 * watchdog or CPU path - nm vmlinux resolves the VA). _ret stays the
 * INFLIGHT sentinel while fn runs; a real return value means it
 * finished and the wedge is later. */
extern volatile u64 bootmark_initcall_fn;	/* initcall fn VA in flight */
extern volatile u32 bootmark_initcall_ret;	/* ret, or INFLIGHT sentinel */
extern volatile u32 bootmark_initcall_cnt;	/* initcalls entered */
extern volatile u32 bootmark_initcall_phase;	/* where in the call it died */
#define BOOTMARK_INITCALL_INFLIGHT	0xdeadbeef
/* bootmark_initcall_phase: sdhci_drv_init (fire191) was trivial yet
 * INFLIGHT, so death lands in the trace/printk window. Split it:
 * 1=in trace_start(printk)  2=in fn()  3=in trace_finish(printk). */
#define BM_IC_TRACE_START	1
#define BM_IC_FN		2
#define BM_IC_TRACE_FINISH	3

static inline void bootmark_clean(volatile void *addr)
{
	/* fire52: marks past 0xC5 were lost across the WDT bite while later
	 * logbuf records survived - civac without a DSB does not guarantee
	 * completion before the reset, so the line can still be dirty in L2.
	 * DSB SY makes the clean complete before the store returns. */
	asm volatile("dc civac, %0\n\tdsb sy" : : "r"(addr) : "memory");
}

static inline void boot_mark(u32 id)
{
	bootmark_last = id;
	bootmark_clean(&bootmark_last);
	/* fire53: .data marks past 0xC5 are lost across the WDT bite (civac
	 * only reaches PoC = L2 on A53; the bite does not flush L2, so dirty
	 * mark lines die while streaming logbuf writes survive in DRAM).
	 * The logbuf is the durable channel - mirror every mark into it. */
	printk(KERN_INFO "BM%02x\n", id);
	/* chain-A lesson 2026-11-26: the bit-bang is state-altering (gpio4
	 * manipulation + cntpct timing + phys TLMM writes through fixmap) and
	 * faults in chains where the counter/tlmm context differs - exception
	 * in bootmark_bb killed every chain-A boot at the first post-0xD1
	 * mark. opt-in per the instrumentation default-off rule. */
	if (bootmark_bb_enabled)
		bootmark_bb(id);
}

#endif /* _ASM_ARM64_BOOTMARK_H */
