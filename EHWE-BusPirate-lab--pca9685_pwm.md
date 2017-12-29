# PCA9685 PWM - i2c lab

## References

* [Adafruit](https://www.adafruit.com/product/815)

* [PCA9685.pdf](https://goo.gl/86SrW3)


## HW connection

| Bus Pirate        | PWM-device        |
| --------------    | ----------------  |
| GND               | GND               |
| +3V3              | VCC               |
| CS                | CS                |
| MISO              | SDO               |
| MOSI              | SDA               |
| CLK               | SCL               |
| AUX               | /OE               |


## Console session test

### Set up BusPirate

```
m <-- for menu
4 <-- for I2C
4 <-- for 100KHz

I2C>W <-- Switch-on 3v3 power
I2C>A <-- Switch-on 3v3 auxiliary pin to supply pull-up grid (optional)
I2C>P <-- Enable pull-ups (optional)
I2C>(1) <-- I2C Address Search
I2C>(1)
Searching I2C address space. Found devices at:
0x00(0x00 W) 0x80(0x40 W) 0x81(0x40 R) 0xE0(0x70 W) 0xE1(0x70 R
```

### Test & setup interactions

For checking the HW, a few simple checks of some register is enough.

Device address: `0x80` (depends on `A0`-`A5` HW settings)

Registers we'll use for this simple validation:

| Register    | Value |
| ----------- | ----- |
| MODE1       | 0x00  |
| MODE2       | 0x01  |


* Software reset (7.6)

```
I2C>[0x80 0x06]  
I2C START BIT
WRITE: 0x80 ACK 
WRITE: 0x06 ACK 
I2C STOP BIT
I2C>
```

* Read `MODE1` register

```
I2C>[0x80 0x00 [0x81 r] 
I2C START BIT
WRITE: 0x80 ACK 
WRITE: 0x00 ACK 
I2C START BIT
WRITE: 0x81 ACK 
READ: 0x11 
NACK
I2C STOP BIT
I2C>
```

This translates to that device is in `SLEEP` and responds to `ALLCALL`

* Enable `AI` then read 2 consecutive registers, `MODE1` and `MODE2`

```
I2C>[0x80 0x00 0x31]
I2C START BIT
WRITE: 0x80 ACK 
WRITE: 0x00 ACK 
WRITE: 0x31 ACK 
I2C STOP BIT
I2C>[0x80 0x00 [0x81 rr]
I2C START BIT
WRITE: 0x80 ACK 
WRITE: 0x00 ACK 
I2C START BIT
WRITE: 0x81 ACK 
READ: 0x31 
READ:  ACK 0x04 
NACK
```

* Command table

For your convenience, here's the commands we used in tabular form:

| Command           | Sequence                |
| ----------------- | ----------------------  |
| SW reset          | `[0x00 0x06]`           |
| read MODE1        | `[0x80 0x00 [0x81 r]`   |
| Set AI            | `[0x80 0x00 0x31]`      |
| read MODE1+2      | `[0x80 0x00 [0x81 rr]`  |

### Set PWMs with explanations

Use `A`, `a` to prepare the analyzer for sampling.

* Set all

For this we'll use the `ALL_LED` control registers `0xFA-0xFB` to set
50% duty cycle for all PWM:s:

```
[0x00 0x06]
[0x80 0x00 0x01]
[0x80 0x00 0x21]
[0x80 0xFA 0x00 0x00]
[0x80 0xFC 0x00 0x08]
```

* Set PWM1 counter phase

```
[0x80 0x0A 0x00 0x08]
[0x80 0x0C 0x00 0x00]
```

* Set PWM2 `0x200` long and offset `0x300`

```
[0x80 0x0E 0x00 0x03]
[0x80 0x10 0x00 0x05]
```

* Set PWM3 `0x100` long and offset `0x800`

```
[0x80 0x12 0x00 0x08]
[0x80 0x14 0x00 0x09]
```

* Set PWM4 `0x200` long and offset `0xE00`

*Notice the fold-over of `0` into the next cycle*

```
[0x80 0x16 0x00 0x0F]
[0x80 0x18 0x00 0x01]
```

### Set PWM0-PWM4

This is the same set-up as above, but without the need of toggling `/OE`.
It's also a more correct way of setting the PWM:s where *when* actuating new
settings does matter.


```
A
[0x00 0x06]
[0x80 0x00 0x01]
[0x80 0x00 0x21]
a
```

Start analyzer now, then continue with:

```
[0x80 0x06  0x00 0x00 0x00 0x08  0x00 0x08 0x00 0x00  0x00 0x03 0x00 0x05  0x00 0x08 0x00 0x09  0x00 0x0F 0x00 0x01]
```

![Image of: pca9685_pwm_analyse_of_console_session.png](pca9685_pwm_analyse_of_console_session.png)

# The real deal with `ehwe`

Now to our `work-bench` :-)

## Check-out the embedded `C`-code

The `work-bench` code resides as usual under `src/embedded` but under the branch
_**BP_SPI_ADXL345_accelerometer**_


## Configure build and run for test-cases

### Chip-select toggle test

Configure:

```bash
cmake $(cat embedded/config.txt) \
    -DCMAKE_BUILD_TYPE=Debug \
    -DWORKBENCH_TEST_CS=YES \
    .
```

Run like:

```bash
./ehwe -d spi:1:bp:master:/dev/ttyUSB0 -v warning  --
```

You'll need a logic analyzer to see the result of this run.

%%Insert gif here%%

### Read status register `0x80`

This is a simple sanity test to check if we're in contact with ADXL345. It's
the same test as in the console session above.


Configure:

```bash
cmake $(cat embedded/config.txt) \
    -DCMAKE_BUILD_TYPE=Debug \
    -DWORKBENCH_STATUS_CHECK=YES \
    .
```

Run like:

```bash
./ehwe -d spi:1:bp:master:/dev/ttyUSB0  --
```

Contents of the status register `0x80` is printed to stdout like this:

```
SPI-ADXL345: Read from config register (0x80)
SPI-ADXL345: Config register (0x80) is: 0xE5
```

If you see `0xE5` - CONGRATZ! All is working. The rest is up to you, but
next section will demonstrate a cool run with live data.


### Continuously read live data


Configure:

```bash
cmake $(cat embedded/config.txt) \
    -DCMAKE_BUILD_TYPE=Debug \
    -DWORKBENCH_LOOP_MEASURE=YES \
    .
```

Run like:

```bash
./ehwe -d spi:1:bp:master:/dev/ttyUSB0  -- -x10
```

This will run the loop 10 times, or whatever value you enter for the
`-x`-option.


To plot the data in "real-time" and record it simultaneously:


```bash
./ehwe -d spi:1:bp:master:/dev/ttyUSB0  -- -x1000 | \
	tee /tmp/sensordata.txt | \
	feedgnuplot  \
		--stream 0.1 \
		--xlen=100 \
		--line \
		--ylabel="Acceleration (g)" \
		--legend 0 "X" \
		--legend 1 "Y" \
		--legend 2 "Z" \
		--ymax=350 \
		--ymin=-350
```

Browse the data in the recording or make a hard-copy like this:

```bash
cat /tmp/sensordata.txt | \
	feedgnuplot  \
		--line \
		--ylabel="Acceleration (g)" \
		--legend 0 "X" \
		--legend 1 "Y" \
		--legend 2 "Z" \
		--ymax=350 \
		--ymin=-350 \
		--hardcopy=/tmp/ADXL345_plot.png
```

The result could look something like this:

<a href="ADXL345_plot.pdf">
  <img src="ADXL345_plot.png" alt="gnuplot of accelerometer" width=800>
</a></br>


*(Click for full resolution plot)*
