---
format: Markdown
categories: sensors sensor devkit Workbenches
toc: yes
title: SparkFun Sensor Kit
...
# Indroduction

This document describes the sensors from Sensor Kit from Sparkfun.

Part number: ``DEV-12797``

* [product page](https://www.sparkfun.com/products/12797)
* [Bus Pirate I2C](http://dangerousprototypes.com/docs/I2C)
* [Bus Pirate I2C guide (old)](http://dangerousprototypes.com/bus-pirate-manual/i2c-guide/)

## I2C pinout for the Bus Pirate socket:

Schematic:

<a href="bp_schematics_pcb/Cct-BusPirate-v3.5.png">
  <img src="bp_schematics_pcb/pinout_sch.png" alt="Scematics Pinout gif">
</a></br>
*Click for full schematics (Dangerous prototypes v3.5)*

Board (SparkFun):

<a href="sparkfun_sensorkit/Bp-cable-color-hk.png">
  <img src="sparkfun_sensorkit/Bp-cable-color-hk.png" alt="Sparkfun Pinout gif" style="width:600px;height:300px;border:0">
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

# I2C sensors

Prerequisites:

``SDA`` and ``SCL`` **need pull-up resistors** to operate directly with the
``BusPirate``. This can be acieved either by connecting external pull-up
resistors of 10K to each pin or by following this guide:

* [BP built-in pull-up's](http://dangerousprototypes.com/docs/Practical_guide_to_Bus_Pirate_pull-up_resistors)

I.e. for BP with HW version < 4, ``AUX`` pin can be connected to ``VPU`` and
pull-up enabled/disabled using the ``A``/``a`` command. Pins are located
conveniently opposite of each other which fits perfectly for a jumper.

## Triple Axis Magnetometer Breakout - HMC5883L

Part number: ``SEN-10530``

External resources:

* [product page](https://www.sparkfun.com/products/10530)
* [Youtube video](https://www.youtube.com/watch?v=sBKHdt0OdPg)
* [Github Audrino](https://github.com/sparkfun/Triple_Axis_Magnetometer-HMC5883L/tree/V_1.2)
* [Reading an HMC5883](http://www.ke8p.us/equipment/reading-an-hmc5883)

Local resources:

* [Breakout board](SparkFun_HMC5883L_Breakout_v12a.pdf)
* [TRM HMC5883L](HMC5883L-FDS.pdf)

Workbench location:

Included in the public domain project ``ehwe_SPIRAM.git`` under the
branch-name ``i2c_magnetometer``.

Connect BustPirate and the [breakout board](SparkFun_HMC5883L_Breakout_v12a.pdf)
as follows:

<a href="sparkfun_sensorkit/magnetometer_and_bp.jpg">
  <img src="sparkfun_sensorkit/magnetometer_and_bp.jpg" alt="magnetometer_and_bp.jpg" style="width:350px;border:0">
</a></br>
*Click for larger picture*

## Console session example

Using BusPirate console
auxiliary

```
m <-- for menu
4 <-- for I2C
3 <-- for 100KHz

I2C>W <-- Switch-on 3v3 power
I2C>A <-- Switch-on 3v3 auxiliary pin to supply pull-up grid (optional)
I2C>P <-- Enable pull-ups (optional)
I2C>(1) <-- I2C Address Search
Searching I2C address space. Found devices at:
0x3C(0x1E W) 0x3D(0x1E R)

I2C>[0x3c 0x00 0x70] <--Set measurement mode to 8-average, 15Hz
I2C START BIT
WRITE: 0x3C ACK
WRITE: 0x00 ACK
WRITE: 0x70 ACK
I2C STOP BIT

I2C>[0x3c 0x01 0xa0] <-- Set gain to 5
I2C START BIT
WRITE: 0x3C ACK
WRITE: 0x01 ACK
WRITE: 0xA0 ACK
I2C STOP BIT

I2C>[0x3c 0x02 0x01] <-- Set to single-measurement mode
I2C START BIT
WRITE: 0x3C ACK
WRITE: 0x02 ACK
WRITE: 0x01 ACK
I2C STOP BIT
I2C>[0x3d r:6] <-- Read 6 bytes
I2C START BIT
WRITE: 0x3D ACK
READ: 0xFF ACK 0xFD ACK 0xFF ACK 0x98 ACK 0x00 ACK 0x5F
NACK
I2C STOP BIT
```

*Note: **optional** above applies for if you use external pull-up resistors.
I.e. if you don't have a jumper between ``AUX``-pin (#5) and ``VPU``-pin (#6).*

## ehwe

### Code

Use the following [HMC5883L workbench-code](i2c_magnetometer_native.c) that
uses native API.

### Configure & build

Configure build as follows:

```
 BUSPIRATE_ENABLE_I2C             ON
 BUSPIRATE_I2C_DFLT_AUTOACK       ON
 BUSPIRATE_I2C_DFLT_AUX_ON        ON
 BUSPIRATE_I2C_DFLT_CS_START_LE   ON
 BUSPIRATE_I2C_DFLT_ENABLE_PULL   ON
 BUSPIRATE_I2C_DFLT_PON           ON
 BUSPIRATE_I2C_DFLT_SPEED         I2CSPEED_100kHz
```

Build:
```bash
make
```

### Run

```bash
./ehwe -d i2c:1:bp:master:/dev/ttyUSB1 -v warning  -- -x10000
```
*``-x`` option denotes numer of times to read a XYZ sample*

Output is on console and should look something like this:

```
$ ./ehwe -d i2c:1:bp:master:/dev/ttyUSB0 -v warning  -- -x10
134    -67    323    356.053
139    -66    336    369.558
134    -66    334    365.880
134    -69    334    366.433
134    -69    342    373.739
129    -67    334    364.261
128    -66    328    358.223
146    -68    336    372.607
133    -66    333    364.601
127    -65    333    362.275
```
*Use a large value for ``-x`` and try rotate the sensor or use a magnet to
change the fields*

To examine the sensor more closely we can plot the data in real-time like this:

```bash
./ehwe -d i2c:1:bp:master:/dev/ttyUSB0 -v warning  -- -x1000 | \
	tee /tmp/sensordata.txt | \
	feedgnuplot  \
		--stream 0.5 \
		--xlen=20 \
		--line \
		--y2 3 \
		--y2label="3Dlen" \
		--ylabel="field strengt" \
		--legend 0 "X" \
		--legend 1 "Y" \
		--legend 2 "Z" \
		--legend 3 "3D length" \
		--ymax=350 \
		--ymin=-350 \
		--y2max=400 \
		--y2min=190
```

Play around with the sensor and the ``gnuplot`` arguments and whence done just
replace ``./ehwe ... |`` with ``cat`` and remove ``--stream`` & ``--xlen`` and
you can blose around in the recording. Seachrch for a interesting section and
make a note of it's ``--xmin`` & ``--max`` and make a hard-copy similar to this example:

```bash
cat /tmp/sensordata.txt | feedgnuplot \
	--line \
	--y2 3 \
	--y2label="3Dlen" \
	--ylabel="field strength" \
	--legend 0 "X" \
	--legend 1 "Y" \
	--legend 2 "Z" \
	--legend 3 "3D length" \
	--ymax=350 \
	--ymin=-350 \
	--y2max=400 \
	--y2min=190 \
	--xmin=60 \
	--xmax=220 \
	--hardcopy=/tmp/3Dmagsens_plot.png
```
The result could look something like this:

<a href="sparkfun_sensorkit/3Dmagsens_plot.pdf">
  <img src="sparkfun_sensorkit/3Dmagsens_plot.png" alt="gnuplot of 3D values" width=800>
</a></br>
*(Click for full resolution plot)*

Notice how the *3D vector-size* is **not** constant when moving/rotating the
sensor. Unless a close-by magnet is interfering, this is an indication of an uncalibrated sensor (per axis gain not normalised).

YouTube: Click to play...

[![YouTube video](https://img.youtube.com/vi/GFeMso9-Sxc/0.jpg)](https://www.youtube.com/watch?v=GFeMso9-Sxc)


