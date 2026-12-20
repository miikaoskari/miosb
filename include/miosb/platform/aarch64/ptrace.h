#ifndef PTRACE_H
#define PTRACE_H

#define S_X0 0
#define S_LR 240
#define S_ELR 256
#define S_SPSR 264
#define S_SP 272
#define S_FRAME_SIZE 288

#ifndef __ASSEMBLER__

#include <stddef.h>
#include "miosb/types.h"

typedef struct
{
    u64 regs[31];
    u64 __pad; /* x30 is stored alone, see entry.S */
    u64 elr;
    u64 spsr;
    u64 sp;
    u64 __pad2; /* keeps frame 16-byte aligned */
} pt_regs;

static_assert(offsetof(pt_regs, regs) == S_X0);
static_assert(offsetof(pt_regs, regs[30]) == S_LR);
static_assert(offsetof(pt_regs, elr) == S_ELR);
static_assert(offsetof(pt_regs, spsr) == S_SPSR);
static_assert(offsetof(pt_regs, sp) == S_SP);
static_assert(sizeof(pt_regs) == S_FRAME_SIZE);
static_assert(S_FRAME_SIZE % 16 == 0);

#endif // __ASSEMBLER__
#endif // PTRACE_H
