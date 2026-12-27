#include "miosb/platform/aarch64/idmap.h"

#include "miosb/platform/aarch64/mmu.h"
#include "miosb/types.h"

void init_idmap(void)
{

    u64 parange = read_aa64mmfr0_parange();

    enable_mmu(25, parange);

    return;
}
