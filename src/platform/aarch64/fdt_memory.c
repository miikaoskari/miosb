#include "miosb/platform/aarch64/fdt_memory.h"

#include <libfdt.h>
#include <stddef.h>

#include "miosb/regions.h"
#include "miosb/types.h"
#include "miosb/dt.h"

static void add_memory_region_from_fdt(void* fdt, int node, region_t *out, int *count);
static void add_reserved_memory_region(u64 start, size_t size, region_t *out, int *count);

region_t g_mem_regions[MAX_MEMORY_REGIONS];
int g_mem_region_count;
region_t g_mem_reserved_regions[MAX_MEMORY_REGIONS];
int g_mem_reserved_region_count;

static void add_memory_region_from_fdt(void* fdt, int node, region_t *out, int *count)
{
    dt_read_reg(fdt, node, MAX_MEMORY_REGIONS, out, count);
}

static void add_reserved_memory_region(u64 start, size_t size, region_t *out, int *count)
{
    out[*count].base = start;
    out[*count].size = size;
    (*count)++;
}

/* memory@40000000 {
 *   reg = <0x00 0x40000000 0x00 0x8000000>;
 *   device_type = "memory";
 * };
 * */
void fdt_find_memory_regions(void* fdt)
{
    g_mem_region_count = 0;

    int node = -1;
    while ((node = fdt_node_offset_by_prop_value(fdt, node, "device_type", "memory", sizeof("memory"))) >= 0) {
        add_memory_region_from_fdt(fdt, node, g_mem_regions, &g_mem_region_count);
        if (g_mem_region_count >= MAX_MEMORY_REGIONS)
            break;
    }

    /* register reserved regions e.g. devicetree, kernel code */
    add_reserved_memory_region(kernel_start(), kernel_size(), g_mem_reserved_regions, &g_mem_reserved_region_count);
    add_reserved_memory_region((uptr)fdt, fdt_totalsize(fdt), g_mem_reserved_regions, &g_mem_reserved_region_count);
}
