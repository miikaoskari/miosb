#include "miosb/platform/aarch64/mmu.h"

#include "miosb/bits.h"
#include "miosb/platform/aarch64/barrier.h"
#include "miosb/platform/aarch64/pgtable.h"
#include "miosb/platform/aarch64/sysreg.h"
#include "miosb/types.h"

void enable_mmu(u64 t0sz, u64 ips)
{
    u64 tcr_val = 0;
    tcr_val |= FIELD_PREP(TCR_EL1_T0SZ_MASK, t0sz);
    tcr_val |= FIELD_PREP(TCR_EL1_TG0_MASK, TCR_EL1_TG0_4K);
    tcr_val |= FIELD_PREP(TCR_EL1_SH0_MASK, TCR_EL1_SH0_INNER);
    tcr_val |= FIELD_PREP(TCR_EL1_ORGN0_MASK, TCR_EL1_RGN_WBWA);
    tcr_val |= FIELD_PREP(TCR_EL1_IRGN0_MASK, TCR_EL1_RGN_WBWA);
    tcr_val |= FIELD_PREP(TCR_EL1_IPS_MASK, ips);
    tcr_val |= TCR_EL1_EPD1;

    write_sysreg(tcr_val, tcr_el1);

    write_sysreg(MAIR_EL1_ATTRIDX(MAIR_EL1_ATTR_NORMAL, MT_NORMAL) |
                 MAIR_EL1_ATTRIDX(MAIR_EL1_ATTR_DEVICE_nGnRnE, MT_DEVICE),
                 mair_el1);

    write_sysreg((u64)l1_table, ttbr0_el1);

    u64 sctlr_val = 0;
    sctlr_val |= SCTLR_EL1_M;

    write_sysreg(sctlr_val, sctlr_el1);

    asm volatile("tlbi vmalle1" : : : "memory");
    dsb(ish);
    isb();

    return;
}

u64 read_aa64mmfr0_parange(void)
{
    u64 mmfr0 = read_sysreg(id_aa64mmfr0_el1);
    u64 parange = FIELD_GET(ID_AA64MMFR0_EL1_PARANGE_MASK, mmfr0);
    return parange;
}
