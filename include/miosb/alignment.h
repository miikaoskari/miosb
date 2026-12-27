/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * alignment.h
 *
 * Copyright (c) 2026 miika
 */

#ifndef MIOSB_ALIGNMENT_H
#define MIOSB_ALIGNMENT_H

/* Includes */



/* Macros & constants */
#define ALIGN_DOWN(x, a) ((x) & ~((a) - 1))
#define ALIGN_UP(x, a) (((x) + (a) - 1) & ~((a) - 1))


/* Types */



/* Global variables */



/* Function prototypes */



/* Inline functions */



#endif /* MIOSB_ALIGNMENT_H */
