# Linux i2c-bus "device"

EHWE support for native i2c. Device in this context means "bus". EHWE is
structured around the concept that each bus is managed by a bus-device.
Usually some form of USB- or serial-device.

On native systems, the "device" part is implicit - or rather, called a
"controller".

To fit into EHWE code-structure, this a device nevertheless.

* Code using native Linux [code](ina233_read_mfr_model_linux_API.c)
