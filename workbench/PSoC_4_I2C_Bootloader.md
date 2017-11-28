--- 
format: markdown
categories: Workbenches
toc: yes
title: Workbench: PSoC 4 I2C Bootloader
  A host side firmware downloader 
... 

# Introduction
This workbench shows how to use the generic API to download a firmware to a
CY8CKIT-040 PSoC 4000 PIONEER KIT

# Pinouts


## Connections

Table of pins we'll use:

| Pin# | Name   | Dir | Circuit Description  |
|:---- | ------ |:---:|:-------------------- |
| 3    | MOSI   | ↔   | SDA - Serial Data    |
| 4    | CLK    | →   | SCL - Serial Clock   |
| 10   | GND    | ⏚   | GND - Signal Ground  |
| 9    | 3v3    | P   | SWV33 - Power (switch able)|
| 5    | AUX    | →   | AUX1 - Alternative Power (switch able)|
| 6    | VPU    | ←   | VEXTERN - Voltage to pull-up grid|

Prerequisites:

``SDA`` and ``SCL`` **need pull-up resistors** to operate directly with the
``BusPirate``. This can be acieved either by connecting external pull-up
resistors of 10K to each pin or by following this guide:

* [BP built-in pull-up's](http://dangerousprototypes.com/docs/Practical_guide_to_Bus_Pirate_pull-up_resistors)

I.e. for BP with HW version < 4, ``AUX`` pin can be connected to ``VPU`` and
pull-up enabled/disabled using the ``A``/``a`` command. Pins are located
conveniently opposite of each other which fits perfectly for a jumper.


#Documents:

*Note: ``FS links`` may be broken as they point to content into the
workbench. This will happen if the workbench has some other content
(which is normal).*

## Up to date

* [AN86526_PSoC_4_I2C_Bootloader.pdf](AN86526_PSoC_4_I2C_Bootloader.pdf) **(FS LINK)**

## Other



#BusPirate console
## Console session example

Using BusPirate console auxiliary

### Setup

```
m <-- for menu
4 <-- for I2C
3 <-- for 100KHz
```
*Note: No pull-ups are needed (nor should be added) as the EVAL-kit already has pull-ups*

### Probe device

* Probing with response for FW=bootloader only
```
I2C>(1) <-- I2C Address Search
Searching I2C address space. Found devices at:
0x11(0x08 R) 0xA0(0x50 W) 0xA1(0x50 R)
```
* Probing with response for FW=bootable (bootloader+application)
```
I2C>(1)
Searching I2C address space. Found devices at:
0x10(0x08 W) 0x11(0x08 R) 0xA0(0x50 W) 0xA1(0x50 R) 
```

* Entering boot (cmd 0x38)
```
I2C>[0x10 0x01 0x38 0x00 0x00 0xc7 0xff 0x17 [0x10 r:11]
I2C START BIT
WRITE: 0x10 NACK 
WRITE: 0x01 NACK 
WRITE: 0x38 NACK 
WRITE: 0x00 NACK 
WRITE: 0x00 NACK 
WRITE: 0xC7 NACK 
WRITE: 0xFF NACK 
WRITE: 0x17 NACK 
Warning: *Short or no pull-up 
I2C START BIT
WRITE: 0x10 ACK 
READ: 0xFF  ACK 0xFF  ACK 0xFF  ACK 0xFF  ACK 0xFF  ACK 0xFF  ACK 0xFF  ACK 0xFF  ACK 0xFF  ACK 0xFF  ACK 0xFF 
NACK
I2C STOP BIT
```

This proves unsuccessful. We have something to compare with however: **Protocol analysis** made when the *PSoC4 host-tool* does the download: 

* [PSoc4_fw_upgrade_via_host_tool.csv](PSoc4_fw_upgrade_via_host_tool.csv ) **(FS LINK)**

##Setup

# Build and run using ``ehwe``
This is the real ehwe workbench makes use of the ``ehwe`` option cascading. 

## Configure run-time defaults
Configure ``cmake`` with the following options:

```
 BUSPIRATE_ENABLE_I2C             ON
 BUSPIRATE_I2C_DFLT_AUTOACK       ON
 BUSPIRATE_I2C_DFLT_AUX_ON        OFF
 BUSPIRATE_I2C_DFLT_CS_START_LE   ON
 BUSPIRATE_I2C_DFLT_ENABLE_PULL   OFF
 BUSPIRATE_I2C_DFLT_PON           ON
 BUSPIRATE_I2C_DFLT_SPEED         I2CSPEED_100kHz
```

## Run example
This example makes use of ``ehwe`` option cascading.
To run it you may for example do:

```bash
./ehwe -d spi:1:bp:master:/dev/ttyUSB0 -v warning  -- \
	-x1 "Hohoho, santa is comming"
```

###Options and arguments

* Option ``-x N``: Where ``N`` is the number of times pattern is consecutively repeated writing.
* ``Arg #1``: Pattern (string). The pattern to write in SPI-RAM
