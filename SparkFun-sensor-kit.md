---
format: Markdown
categories: sensors sensor devkit Workbenches
toc: yes
title: SparkFun Sensor Kit
...

# Introduction

[`ehwe`](Home)-labs using sensors from SparkFun's `Sensor Kit` with `BusPirate` as
HW-interface for [`ehwe`](Home).

Part number: [`DEV-13754`](https://www.sparkfun.com/products/13754)

* [Product page](https://www.sparkfun.com/products/12797)
* [Bus Pirate I2C](http://dangerousprototypes.com/docs/I2C)
* [Bus Pirate I2C guide (old)](http://dangerousprototypes.com/bus-pirate-manual/i2c-guide/)

## I2C pin-out for the Bus Pirate socket:

Schematic:

<a href="bp_schematics_pcb/Cct-BusPirate-v3.5.png">
  <img src="bp_schematics_pcb/pinout_sch.png" alt="Scematics Pinout gif">
</a></br>
*Click for full schematics (Dangerous prototypes v3.5)*

BusPirate board (SparkFun version):

<a href="BP-cable-color-hk.png">
  <img src="BP-cable-color-hk.png" alt="Sparkfun Pinout gif" style="width:600px;height:300px;border:0">
</a></br>
*Note: Mirrored compared to above schematic. Also note that the key-notch
**points inwards** on ``Dangerous Prototype's Buspirate``, i.e.  the whole
connector is rotated 180 compared to ``SparFun's``. See the [Dangerous
prototype v3.5](../bp_schematics_pcb/Brd-BusPirate-v3.5.png) board for
comparison.*


Table of pins we'll use:

| Pin# | Name   | Dir | Circuit Description  |
|:---- | ------ |:---:|:-------------------- |
| 3    | MOSI   | ↔   | SDA - Serial Data    |
| 4    | CLK    | →   | SCL - Serial Clock   |
| 10   | GND    | ⏚   | GND - Signal Ground  |
| 9    | 3v3    | P   | SWV33 - Power (switch able)|
| 5    | AUX    | →   | AUX1 - Alternative Power (switch able)|
| 6    | VPU    | ←   | VEXTERN - Voltage to pull-up grid|

## SPI pin-out for the Bus Pirate socket:

_**Under contruction**_

# Labs

## I2C chips

Prerequisites:

``SDA`` and ``SCL`` **need pull-up resistors** to operate directly with the
``BusPirate``. This can be achieved either by connecting external pull-up
resistors of 10K to each pin or by following this guide:

* [BP built-in pull-up's](http://dangerousprototypes.com/docs/Practical_guide_to_Bus_Pirate_pull-up_resistors)

I.e. for BP with HW version < 4, ``AUX`` pin can be connected to ``VPU`` and
pull-up enabled/disabled using the ``A``/``a`` command. Pins are located
conveniently opposite of each other which fits perfectly for a jumper.

### Labs

* [Triple Axis Magnetometer Breakout - HMC5883L](EHWE-BusPirate-lab--HMC5883L-magnetometer)


## SPI chips

_**Under contruction**_

### Labs

* [Triple Axis Accelerometer Breakout - ADXL345](EHWE-BusPirate-lab--ADXL345-accelerometer)
