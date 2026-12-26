/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * dt.c
 *
 * Copyright (c) 2026 miika
 */

/* Includes */
#include "miosb/types.h"
#include <dt.h>
#include <libfdt.h>

/* Macros & constants */



/* Types */



/* Static function prototypes */



/* Global variables */



/* Static variables */



/* Static functions */



/* Public functions */
u64 dt_read_cells(const fdt32_t *reg, int cells)
{
    u64 v = 0;
    for (int i = 0; i < cells; i++)
        v = (v << 32) | fdt32_to_cpu(reg[i]);
    return v;
}

int dt_read_reg(const void* fdt, int node, int max, region_t *regions, int *region_count)
{
    const int parent = fdt_parent_offset(fdt, node);
    if (parent < 0)
        return 0;

    int size_cells = fdt_size_cells(fdt, parent);
    int address_cells = fdt_address_cells(fdt, parent);
    if (size_cells < 0 || address_cells < 0)
        return 0;

    int len = 0;
    const fdt32_t* reg = fdt_getprop(fdt, node, "reg", &len);
    if (!reg || len <= 0)
        return 0;

    /* index:    0     1          2     3        4     5          6     7
     * reg = < 0x00  0x08000000  0x00  0x10000  0x00  0x080a0000  0x00  0xf60000 >
     *         └── address ───┘  └── size ──┘   └── address ───┘  └── size ───┘
     *         └────────── entry 0 ─────────┘   └────────── entry 1 ──────────┘
     *         i = 0                            i = 4
     */
    int stride = size_cells + address_cells;
    int total_cells = len / (int)sizeof(fdt32_t);

    for (int i = 0; i + stride <= total_cells && *region_count < max; i += stride)
    {
        u64 size = dt_read_cells(reg + i + address_cells, size_cells);
        if (size == 0)
            continue;

        u64 base = dt_read_cells(reg + i, address_cells);

        regions[*region_count].size = size;
        regions[*region_count].base = base;
        (*region_count)++;
    }

    return *region_count;
}
