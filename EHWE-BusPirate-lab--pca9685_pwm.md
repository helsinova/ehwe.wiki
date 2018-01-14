# PCA9685 PWM - i2c lab

## References

* [Adafruit](https://www.adafruit.com/product/815)
* [PCA9685.pdf](https://goo.gl/86SrW3)
* [BusPirate voltage  tolerance](http://dangerousprototypes.com/docs/Mixed_voltage_interfacing_with_the_Bus_Pirate#5.0volts)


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

What's interesting with this set-up/graph:

* The chips *individual* staggering ability (or *phase delay*). See Ch2-3
* On-setting with period overlap (Ch4)

# The real deal with `ehwe`

The code for this lab is a little more advanced and it's made into a
optimized driver due to the quite poor performance of `BusPirate` in i2c,
even in binary mode as when run under `ehwe`.

The lab will however not dig deeply in the code of the
work-bench, rather it's command-line interface. All you need to do is to
set-up the HW-interfacing and compile the code.

Before we continue we'll do a minor change in the HW-interfacing to the PWM
breakout.

* Currently there's no API transparent way in `ehwe` to control a GPIO-pin
  for `/OE` and we don't actually need it. So tie that input to `GND`.

* Startup sequence will toggle `BusPirate` Power setting for a short while.
  This will reset `PCA9685` which in this Lab is an undesired effect as we
  want the circuit to remember where it were and we want to only add new
  commands to it for each invocation.
  Hence, tie VCC of the breakout to an external 5V. (Same source as for
  powering the `+5V` should be OK).

* BP:s communication interface is `3v3` however and we need a level-shifter.
  BP has one built-in, but you need the following to make it work:
   * Tie BP:s `+5V` with `WPU`
   * Make sure you have the following `CMake` settings:
   		* `-DBUSPIRATE_I2C_DFLT_ENABLE_PULLUPS=ON`
		* `-DBUSPIRATE_I2C_DFLT_PON=ON`



### Check-out the embedded `C`-code

The `work-bench` code resides as usual under `src/embedded` but under the branch
**BP_i2c_pca9685_pwm**


### Configure & build

```bash
cd src
cmake $(cat embedded/config.txt) -DCMAKE_BUILD_TYPE=Debug
make
```

Note that the configuration mentioned in the introduction of this section is
already taken care of but please check it just in case. The wrong
voltages/pull-up options can break either `BP` or `pwm9685`.


### Run

The code for this lab emphasis on transparency and is designed to be able to
work with any bus-interface. Therefore details about how to run `ehwe` will
not be covered in this lab. Check the man-page if you need. For `BP` you'd
probably invoke the lab as follows:

```bash
./ehwe -d i2c:1:bp:master:/dev/ttyUSB0 -v error -- WORK_BENCH_OPTIONS
```

*Hint: wrap ehwe invocation in a shell-shript as above and append only the
work-bench options tho this wrapper*

Options after `--` are sent to the work-bench's `main()` as is and are described
below. The main program parses the options and interacts directly for each
option, then exit's. I.e.:

* You can pass the same option several times
* Order of the options highly matter
* Append the command `time` before `./ehwe` to get an idea of how
  options affect the optimization of the driver. The differences are (for
  BP) quite huge.

```
   R    Reset PWM-device
   i    PWM index to refer to for next-coming options. You may want to use
        this option several times
   p    Set PWM at current index and increment index
   P    Read and print PWM at current index and increment index by one.
   f    Set PWM-frequency 24-1526 Hz
   F    Print device PWM-frequency
   s    Explicitly sync device registers with the driver. This option also
        enables the optimization (cashing)
   d    Dump registers in human readable form. Implies s-option
   D    Dump registers in HEX-form. Implies s-option
   t    Set a pre-defined PWM test-pattern PWM-0 - PWM-5
```

#### Some examples using BusPirate:

```bash
time ./ehwe -d i2c:1:bp:master:/dev/ttyUSB0 -v error -- -R
```

*Explanation:* Resets device.

```bash
time ./ehwe -d i2c:1:bp:master:/dev/ttyUSB0 -v error -- \
    -f50 \
    -st \
    -i7 -p 0x100:0x200 \
    -i0 -PPPPPPPP \
    -d -D -F
```

*Explanation:*

* Change current PWM-frequency to `50Hz` (from reset-default of `200Hz` if
  executed after the above invocation).
* Sync the device, enable cashing optimization and invoke test-pattern for
  `PWM-0` - `PWM-5`
* Set `PWM-7` staggered `0x100` from period start and lasting for `0x100`
  (`0x200`-`0x100`). I.e. duty-cycle is: $0x100/0x1000= 1/16= 6.25\%$
* Starting from index `0`, print the PWM-settings for 8 PWM:s  -i.e. print
  settings for `PWM-0` to `PWM-7`.
* Print registers and PWM frequency in various formats.

Feel free to change the options. Observe the total time printed on stdout
and patterns on analyzer.

Below is a image of a variation of the options.

*(Can you figure out which?)*

![Image of: pca968_pwm_changing_frequency.png](pca968_pwm_changing_frequency.png)

* Q: Can you figure out which variation? (*Hint:* order...)

* Q: What else can you analyze from the graph? (*Hint:* At least two important
aspects)

