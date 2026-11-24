// SPDX-License-Identifier: GPL-2.0-only
// Copyright 2023 Google LLC
// Author: Ard Biesheuvel <ardb@google.com>

#include <linux/types.h>
#include <linux/sizes.h>

#include <asm/memory.h>
#include <asm/pgalloc.h>
#include <asm/pgtable.h>

#include "pi.h"

/**
 * map_range - Map a contiguous range of physical pages into virtual memory
 *
 * @pte:		Address of physical pointer to array of pages to
 *			allocate page tables from
 * @start:		Virtual address of the start of the range
 * @end:		Virtual address of the end of the range (exclusive)
 * @pa:			Physical address of the start of the range
 * @prot:		Access permissions of the range
 * @level:		Translation level for the mapping
 * @tbl:		The level @level page table to create the mappings in
 * @may_use_cont:	Whether the use of the contiguous attribute is allowed
 * @va_offset:		Offset between a physical page and its current mapping
 * 			in the VA space
 */
void __init map_range(u64 *pte, u64 start, u64 end, u64 pa, pgprot_t prot,
		      int level, pte_t *tbl, bool may_use_cont, u64 va_offset)
{
	u64 cmask = (level == 3) ? CONT_PTE_SIZE - 1 : U64_MAX;
	u64 protval = pgprot_val(prot) & ~PTE_TYPE_MASK;
	int lshift = (3 - level) * (PAGE_SHIFT - 3);
	u64 lmask = (PAGE_SIZE << lshift) - 1;

	start	&= PAGE_MASK;
	pa	&= PAGE_MASK;

	/* Advance tbl to the entry that covers start */
	tbl += (start >> (lshift + PAGE_SHIFT)) % PTRS_PER_PTE;

	/*
	 * Set the right block/page bits for this level unless we are
	 * clearing the mapping
	 */
	if (protval)
		protval |= (level < 3) ? PMD_TYPE_SECT : PTE_TYPE_PAGE;

	while (start < end) {
		u64 next = min((start | lmask) + 1, PAGE_ALIGN(end));

		if (level < 3 && (start | next | pa) & lmask) {
			/*
			 * This chunk needs a finer grained mapping. Create a
			 * table mapping if necessary and recurse.
			 */
			if (pte_none(*tbl)) {
				*tbl = __pte(__phys_to_pte_val(*pte) |
					     PMD_TYPE_TABLE | PMD_TABLE_UXN);
				*pte += PTRS_PER_PTE * sizeof(pte_t);
			}
			map_range(pte, start, next, pa, prot, level + 1,
				  (pte_t *)(__pte_to_phys(*tbl) + va_offset),
				  may_use_cont, va_offset);
		} else {
			/*
			 * Start a contiguous range if start and pa are
			 * suitably aligned
			 */
			if (((start | pa) & cmask) == 0 && may_use_cont)
				protval |= PTE_CONT;

			/*
			 * Clear the contiguous attribute if the remaining
			 * range does not cover a contiguous block
			 */
			if ((end & ~cmask) <= start)
				protval &= ~PTE_CONT;

			/* Put down a block or page mapping */
			*tbl = __pte(__phys_to_pte_val(pa) | protval);
		}
		pa += next - start;
		start = next;
		tbl++;
	}
}

asmlinkage u64 __init create_init_idmap(pgd_t *pg_dir, pteval_t clrmask)
{
	u64 ptep = (u64)pg_dir + PAGE_SIZE;
	pgprot_t text_prot = PAGE_KERNEL_ROX;
	pgprot_t data_prot = PAGE_KERNEL;
	/* BISECT 2026-11-18: el3rt region must be NON-CACHEABLE so that
	 * post-MMU-on marker/fault stores reach DRAM immediately and survive
	 * the WDT warm reset (which invalidates dcache without flushing). */
	pgprot_t nc_prot = __pgprot((pgprot_val(PAGE_KERNEL_EXEC) & ~PTE_ATTRINDX(7)) |
				   PTE_ATTRINDX(MT_NORMAL_NC));

	pgprot_val(text_prot) &= ~clrmask;
	pgprot_val(data_prot) &= ~clrmask;
	pgprot_val(nc_prot) &= ~clrmask;

	map_range(&ptep, (u64)_stext, (u64)__initdata_begin, (u64)_stext,
		  text_prot, IDMAP_ROOT_LEVEL, (pte_t *)pg_dir, false, 0);
	map_range(&ptep, (u64)__initdata_begin, (u64)_end, (u64)__initdata_begin,
		  data_prot, IDMAP_ROOT_LEVEL, (pte_t *)pg_dir, false, 0);
	/* BISECT 2026-11-18: map the whole el3rt page (PA 0x9F000000-0x9F010000)
	 * RWX non-cacheable so that (a) early boot code can store progress
	 * markers post-MMU-on (visible in DRAM even after a WDT reset) and
	 * (b) the EL1/EL2 vector pages (VBAR 0x9F008000 / 0x9F007800) are
	 * executable, so a post-MMU fault is caught by el3rt. */
	map_range(&ptep, 0x9F000000UL, 0x9F010000UL, 0x9F000000UL,
		  nc_prot, IDMAP_ROOT_LEVEL, (pte_t *)pg_dir, false, 0);
	/* fire39: map TLMM (PA 0x01000000-0x01300000: GPIO4 cfg 0x01004000,
	 * OUT_SET/CLR 0x01200040/0x01200020) NC RWX as well, so el3rt's
	 * el1_fault bit-bang report works post-MMU-on. Before this the TLMM
	 * write took a translation fault and re-entered el1_fault, which
	 * overwrote the ORIGINAL fault's ESR/ELR/FAR (fire38). */
	map_range(&ptep, 0x01000000UL, 0x01300000UL, 0x01000000UL,
		  nc_prot, IDMAP_ROOT_LEVEL, (pte_t *)pg_dir, false, 0);
	/* BISECT 2026-11-24: map the BLSP1 UART2 DM (PA 0x78B0000) NC RWX so
	 * head.S UMARK bytes keep flowing on ch1 across the MMU-on
	 * transition and inside __primary_switched, where no kernel MMIO
	 * mapping exists yet. Dead after cpu_uninstall_idmap. */
	map_range(&ptep, 0x078B0000UL, 0x078C0000UL, 0x078B0000UL,
		  nc_prot, IDMAP_ROOT_LEVEL, (pte_t *)pg_dir, false, 0);

	return ptep;
}
