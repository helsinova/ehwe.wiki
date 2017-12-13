# ADXL347 Accelerometer - SPI lab

## References

* [BusPirate und ADXL345](http://0x0001.de/tech/buspirate-und-adxl345/)
  (German)
* code-ref here

## HW connection

| Bus Pirate        | Break-out PCB     |
| --------------    | ----------------  |
| GND               | GND               |
| +3V3              | VCC               |
| CS                | CS                |
| MISO              | SDO               |
| MOSI              | SDA               |
| CLK               | SCL               |


## Console session test

From Florian's reference, we'll just change the clock-speed to 5MHz. I.e.

```
HiZ>m
1. HiZ
2. 1-WIRE
3. UART
4. I2C
5. SPI
6. 2WIRE
7. 3WIRE
8. LCD
x. exit(without change)

(1)>5
Set speed:
 1. 30KHz
 2. 125KHz
 3. 250KHz
 4. 1MHz

(1)>4
Clock polarity:
 1. Idle low *default
 2. Idle high

(1)>2
Output clock edge:
 1. Idle to active
 2. Active to idle *default

(2)>1
Input sample phase:
 1. Middle *default
 2. End

(1)>1
CS:
 1. CS
 2. /CS *default

(2)>2
Select output type:
 1. Open drain (H=Hi-Z, L=GND)
 2. Normal (H=3.3V, L=GND)

(1)>2
```

For checking the HW, a simple check of a status register enough:

```
Ready
SPI>[0b10000000 r]
/CS ENABLED
WRITE: 0x80 
READ: 0xE5 
/CS DISABLED
SPI>
```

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
