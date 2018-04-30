/***************************************************************************
 *   Copyright (C) 2018 by Michael Ambrus                                  *
 *   michael@helsinova.se                                                  *
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 *   This program is distributed in the hope that it will be useful,       *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
 *   GNU General Public License for more details.                          *
 *                                                                         *
 *   You should have received a copy of the GNU General Public License     *
 *   along with this program; if not, write to the                         *
 *   Free Software Foundation, Inc.,                                       *
 *   59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.             *
 ***************************************************************************/
/*   Test-program for INA233 using Linux API                               *
 *                                                                         *
 *   Read the model-string using 2 different methods.                      *
 *                                                                         *
 *   Embedded prerequisite: Branch BP_i2c_ina233_amp-pwr                   *
 *                                                                         *
 *   Bit-bang i2c-driver load example:                                     *
 *     sudo modprobe i2c-parport-light type=7 base=0xC050                  *
 ***************************************************************************/
#include <stdio.h>
#include <fcntl.h>
#include <linux/i2c-dev.h>
#include <errno.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include "../embedded/pm_ina233_device.h"

#define I2C_ADDR 0x40

#ifdef I2C_SIMPLE
/* No detailed control of start/stop bits */

int main(void)
{
    char buffer[8] = { 0 };
    int fd;

    fd = open("/dev/i2c-6", O_RDWR);

    if (fd < 0) {
        printf("Error opening file: %s\n", strerror(errno));
        return 1;
    }

    if (ioctl(fd, I2C_SLAVE, I2C_ADDR) < 0) {
        printf("ioctl error: %s\n", strerror(errno));
        return 1;
    }

    buffer[0] = CMD_MFR_MODEL;
    write(fd, buffer, 1);

    read(fd, buffer, sizeof(buffer) - 1);
    printf("%s\n", &buffer[1]);
    return 0;
}
#else

#include <linux/i2c.h>

int main(void)
{
    unsigned char inbuf[8] = { 0 }, outbuf[1];
    struct i2c_rdwr_ioctl_data packets;
    struct i2c_msg msgs[2];
    int fd;

    fd = open("/dev/i2c-6", O_RDWR);

    if (fd < 0) {
        printf("Error opening file: %s\n", strerror(errno));
        return 1;
    }

    outbuf[0] = CMD_MFR_MODEL;
    msgs[0].addr = I2C_ADDR;
    msgs[0].flags = 0;
    msgs[0].len = sizeof(outbuf);
    msgs[0].buf = outbuf;

    msgs[1].addr = I2C_ADDR;
    msgs[1].flags = I2C_M_RD /*| I2C_M_NOSTART */ ;
    msgs[1].len = sizeof(inbuf) - 1;
    msgs[1].buf = inbuf;

    packets.msgs = msgs;
    packets.nmsgs = 2;
    if (ioctl(fd, I2C_RDWR, &packets) < 0) {
        perror("Unable to send data");
        return 1;
    }
    printf("%s\n", &inbuf[1]);

    return 0;
}
#endif
