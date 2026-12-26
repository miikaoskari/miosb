#include <stddef.h>

#include "miosb/driver.h"

int gicv3_probe(device_t *dev);
int gicv3_driver_init(device_t *dev);

int gicv3_probe(device_t *dev)
{
    return 0;
}

int gicv3_driver_init(device_t *dev)
{
    // enables gic cpu -> gicc_ctlr_b group 0
    return 0;
}

DECLARE_DRIVER driver_t gicv3_driver = {
    .init = gicv3_driver_init,
    .name = "gic-v3",
    .compatible = COMPATIBLE("arm,gic-v3"),
    .probe = gicv3_probe,
};
