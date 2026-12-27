/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * pgtable.c
 *
 * Copyright (c) 2026 miika
 */

/* Includes */

#include "miosb/platform/aarch64/pgtable.h"
#include "miosb/alignment.h"
#include "miosb/panic.h"

#include <malgos/allocators/arena.h>

/* Macros & constants */
/*
 * Single flat pool that every level of the identity map is carved out of,
 * bump-allocated one table at a time (cf. Linux's init_pg_dir). The first
 * table handed out becomes the L1 root; walking down to 4KB pulls further
 * L2/L3 tables from the same pool as they're needed.
 */
#define PGTABLE_POOL_TABLES 32


/* Types */



/* Static function prototypes */



/* Global variables */
u64 *l1_table = nullptr;


/* Static variables */
__attribute__((aligned(GRANULE_SIZE))) static u64 pgtable_pool[PGTABLE_POOL_TABLES][TABLE_ENTRIES_COUNT];
static mlg_arena_t arena;


/* Static functions */

/**
 * Returns the next-level table `entry` points to, allocating and linking one from the pool if absent.
 */
static u64 *table_walk(u64 *entry)
{
    if ((*entry & PTE_TYPE_MASK) != PTE_TYPE_TABLE)
    {
        u64 *table = pgtable_alloc();
        *entry = pte_table((u64)table);
    }

    return (u64 *)(*entry & PTE_ADDR_MASK);
}


/* Public functions */
u64 *pgtable_alloc(void)
{
    u64 *table = mlg_arena_alloc_zero(&arena, GRANULE_SIZE, GRANULE_SIZE);
    if (!table)
    {
        panic("out of memory for page tables");
    }

    return table;
}

void map_region(u64 start, u64 end, unsigned attridx, bool exec)
{
    u64 region_start = ALIGN_DOWN(start, GRANULE_SIZE);
    u64 region_end = ALIGN_UP(end, GRANULE_SIZE);

    if (l1_table == nullptr)
    {
        mlg_arena_init(&arena, pgtable_pool, sizeof(pgtable_pool));
        l1_table = pgtable_alloc();
    }

    for (u64 pa = region_start; pa < region_end; pa += GRANULE_SIZE)
    {
        u64 *l2_table = table_walk(&l1_table[L1_IDX(pa)]);
        u64 *l3_table = table_walk(&l2_table[L2_IDX(pa)]);
        l3_table[L3_IDX(pa)] = pte_page(pa, attridx, exec);
    }

    return;
}
