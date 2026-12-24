#include <stddef.h>

#include "miosb/driver.h"

int pl011_probe(device_t* dev);
void pl011_driver_init(device_t* dev);

int pl011_probe(device_t* dev)
{
    return 0;
}

void pl011_driver_init(device_t* dev)
{
    return;
}

DECLARE_DRIVER driver_t pl011_driver = {
    .init = pl011_driver_init,
    .name = "pl011",
    .compatible = COMPATIBLE("arm,pl011"),
    .probe = pl011_probe,
    .type = DRIVER_TYPE_SERIAL,
};
