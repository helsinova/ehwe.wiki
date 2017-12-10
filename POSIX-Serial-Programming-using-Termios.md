
## References
Oldie but Goldie's: 
* [Serial Programming Guide for POSIX Operating Systems -5th Edition](https://www.cmrr.umn.edu/~strupp/serial.html#CONTENTS)

## Setting speed problem

* Difference between Linux and Cygwin regarding `speed` formatting in this
[hint](http://cygwin.1069669.n5.nabble.com/Reading-data-from-ttyS-fails-td52082.html)
* Also if `stty` doesn't have lots of `#ifdefs`:
[stty source](https://github.com/wertarbyte/coreutils/blob/master/src/stty.c#L1298)
* Cygwin [`termios.h`](https://github.com/openunix/cygwin/blob/master/winsup/cygwin/include/sys/termios.h#L191)
