#! /bin/sh
if [ "$1" == "" ]; then
echo "parameter is none" 
exit 1
fi

num=`echo $1 | awk -F "" '{print $NF}'`
if [ $num = 1 ]; then
mntdir=sda1
else
mntdir=$1
fi
 echo "mntdir:$mntdir"
mounted=`mount | grep $1 | wc -l`

# mounted, assume we umount
if [ $mounted -ge 1 ]; then
	echo "R/tmp/mnt/$1" 
	echo "R/tmp/mnt/$1"
	killall smbd
	simple_cache 0
	
	disks=` mount | grep $1 | awk '{print \$1}'`
	for i in $disks; do
	     echo "umount" $i >> /tmp/a 
	     umount $i
	done 

	if ! rm -r "/tmp/mnt/$mntdir"; then
			echo "del /tmp/mnt error"
	fi
	
	df > /tmp/df_file
# not mounted, lets mount under /media
else

	if ! mkdir -p "/tmp/mnt/$mntdir"; then
			exit 1
	fi
		
	if ! mount -t ntfs-3g -o force "/dev/$1" "/tmp/mnt/$mntdir" ; then
		if ! mount -t vfat -o iocharset=utf8,rw,fmask=0000,dmask=0000 "/dev/$1" "/tmp/mnt/$mntdir"; then
		# failed to mount, clean up mountpoint
			if ! rm -r "/tmp/mnt/$mntdir"; then
			exit 1
			fi
		fi
	fi
	
	num=`echo $1 | awk -F "" '{print $NF}'`
	if [ $num = 1 ]; then
	mkdir -p /tmp/mnt/sda1/usb
	mkdir -p /tmp/mnt/sda1/share
	fi
	echo "A/tmp/mnt/$1" 
	echo "A/tmp/mnt/$1" 
	
	df > /tmp/df_file
	
	smb_num=`mount | grep smbd | wc -l`
	usb_share_enable=`nvram get usb_share_enable`
	if [ $usb_share_enable = 1 -a $smb_num = 0 ];then
		smbd &
	fi
	
	simple_cache 1

fi

exit 0

