/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * dt.h
 *
 * Copyright (c) 2026 miika
 */

#ifndef MIOSB_DT_H
#define MIOSB_DT_H

/* Includes */
#include "miosb/types.h"
#include "miosb/regions.h"
#include <libfdt.h>


/* Macros & constants */



/* Types */



/* Global variables */



/* Function prototypes */
u64 dt_read_cells(const fdt32_t *reg, int cells);
int dt_read_reg(const void* fdt, int node, int max, region_t *regions, int *region_count);


/* Inline functions */



#endif /* MIOSB_DT_H */
