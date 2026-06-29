mount -t sysfs sysfs /sys
mount -t ramfs mdev /dev
mount -t usbfs usbfs /proc/bus/usb
mkdir /dev/pts

mdev -s
mknod /dev/ram b 1 1
mknod /dev/spiS0 c 217 0
mknod /dev/i2cM0 c 218 0
mknod /dev/swnat0 c 210 0
mknod /dev/rdm0 c 253 0
mknod /dev/hwnat0 c 220 0
mknod /dev/acl0 c 230 0
mknod /dev/PCM c 233 0
mkdir /dev/net
mknod /dev/gpio c 252 0
mknod /dev/mtr0 c 250 0
mknod /dev/I2S c 234  0
mknod /dev/video0 c  81 0 
mknod /dev/ac0 c 240  0
mknod /dev/flash0 c  200 0
mknod /dev/net/tun c 10 200





echo "/sbin/mdev" > /proc/sys/kernel/hotplug

