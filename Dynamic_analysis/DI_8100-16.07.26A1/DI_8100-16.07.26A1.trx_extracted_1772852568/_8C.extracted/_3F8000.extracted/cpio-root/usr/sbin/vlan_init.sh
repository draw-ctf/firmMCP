
#!/bin/sh

# $Id: config-vlan.sh,v 1.27 2009-01-14 11:49:07 winfred Exp $
#
# usage: config-vlan.sh <switch_type> <vlan_type>
#   switch_type: 0=IC+, 1=vtss
#   vlan_type: 0=no_vlan, 1=vlan, LLLLW=wan_4, WLLLL=wan_0
# 



usage()
{
	echo "Usage:"

	echo "  $0 LLLLW - config RT3052 with VLAN and WAN at port 4"
	echo "  $0 WLLLL - config RT3052 with VLAN and WAN at port 0"
	echo "  $0 W1234 - config RT3052 with VLAN 5 at port 0 and VLAN 1~4 at port 1~4"
	echo "  $0 12345 - config RT3052 with VLAN 1~5 at port 0~4"
	echo "  $0 GW - config RT3052 with WAN at Giga port"
	exit 0
}


config3052()
{
	switch reg w 14 405555
	switch reg w 50 2001
	switch reg w 54 4003
	switch reg w 58 6005
	switch reg w 98 7f3f
#disable double tag
	switch reg w e4 0

	if [ "$1" = "LLLLL" ]; then
		switch reg w 40 1001
		switch reg w 44 1001
		switch reg w 48 1001
		switch reg w 70 ffffff5f
		switch reg w 74 ffffffff
	#do not use 1q vlan
		switch reg w 98 7f7f	
	elif [ "$1" = "LLLLW" ]; then
		switch reg w 40 1001
		switch reg w 44 1001
		switch reg w 48 1002
		switch reg w 70 ffff504f
		switch reg w 74 ffffffff
	elif [ "$1" = "LLLWW" ]; then
		switch reg w 40 1001
		switch reg w 44 2001
		switch reg w 48 1003
		switch reg w 70 ff504847
		switch reg w 74 ffffffff
	elif [ "$1" = "LLWWW" ]; then
		switch reg w 40 1001
		switch reg w 44 3002
		switch reg w 48 1004
		switch reg w 70 50484443
		switch reg w 74 ffffffff
	elif [ "$1" = "LWWWW" ]; then
		switch reg w 40 2001
		switch reg w 44 4003
		switch reg w 48 1005
		switch reg w 70 48444241
		switch reg w 74 ffffff50
	elif [ "$1" = "WLLLL" ]; then
		switch reg w 40 1002
		switch reg w 44 1001
		switch reg w 48 1001
		switch reg w 70 ffff417e
	elif [ "$1" = "W1234" ]; then
		switch reg w 40 1005
		switch reg w 44 3002
		switch reg w 48 1004
		switch reg w 70 50484442
		switch reg w 74 ffffff41
	elif [ "$1" = "12345" ]; then
		switch reg w 40 2001
		switch reg w 44 4003
		switch reg w 48 1005
		#switch reg w 70 7e7e7e41
		#switch reg w 74 ffffff7e
		switch reg w 70 48444241
		switch reg w 74 ffffff50
	elif [ "$1" = "L123" ]; then
		switch reg w 40 1001
		switch reg w 44 2001
		switch reg w 48 1003
		switch reg w 70 ff504847
#		switch reg w 74 ffffff50	
	elif [ "$1" = "GW" ]; then
		switch reg w 40 1001
		switch reg w 44 1001
		switch reg w 48 2001
		switch reg w 70 ffff605f
	fi
}

restore3052()
{
	switch reg w 14 5555
	switch reg w 40 1001
	switch reg w 44 1001
	switch reg w 48 1001
	switch reg w 4c 1
	switch reg w 50 2001
	switch reg w 70 ffffffff
	switch reg w 98 7f7f
	switch reg w e4 7f
}

if [ "$1" = "0" ]; then
	restore3052
elif [ "$1" = "L12345" ]; then
	config3052 LLLLL
	ifconfig eth2 up
elif [ "$1" = "L1234" ]; then
	config3052 LLLLW
	ifconfig eth2 up
	ifconfig eth2 down
	ifconfig eth2 up
	vconfig add eth2 1
	vconfig add eth2 2
	ifconfig eth2.1 up
	ifconfig eth2.2 up
elif [ "$1" = "L123" ]; then
	config3052 LLLWW
	ifconfig eth2 up
	ifconfig eth2 down
	ifconfig eth2 up
	vconfig add eth2 1
	vconfig add eth2 2
	vconfig add eth2 3
	ifconfig eth2.1 up
	ifconfig eth2.2 up
	ifconfig eth2.3 up	

elif [ "$1" = "L12" ]; then
	config3052 LLWWW
	ifconfig eth2 up
	ifconfig eth2 down
	ifconfig eth2 up
	vconfig add eth2 1
	vconfig add eth2 2
	vconfig add eth2 3
	vconfig add eth2 4
	ifconfig eth2.1 up
	ifconfig eth2.2 up
	ifconfig eth2.3 up
	ifconfig eth2.4 up	

elif [ "$1" = "L1" ]; then
	config3052 LWWWW
	ifconfig eth2 up
	ifconfig eth2 down
	ifconfig eth2 up
	vconfig add eth2 1
	vconfig add eth2 2
	vconfig add eth2 3
	vconfig add eth2 4
	vconfig add eth2 5
	ifconfig eth2.1 up
	ifconfig eth2.2 up
	ifconfig eth2.3 up
	ifconfig eth2.4 up
	ifconfig eth2.5 up			
		
elif [ "$1" = "LLLLW" ]; then
	config3052 LLLLW
	ifconfig eth2 up
	ifconfig eth2 down
	ifconfig eth2 up
	vconfig add eth2 1
	vconfig add eth2 2
	ifconfig eth2.1 up
	ifconfig eth2.2 up
elif [ "$1" = "WLLLL" ]; then
	config3052 WLLLL
	ifconfig eth2 up
	ifconfig eth2 down
	ifconfig eth2 up
	vconfig add eth2 1
	vconfig add eth2 2
	ifconfig eth2.1 up
	ifconfig eth2.2 up
elif [ "$1" = "W1234" ]; then
	config3052 W1234
	ifconfig eth2 up
	vconfig add eth2 1
	vconfig add eth2 2
	ifconfig eth2.1 up
	ifconfig eth2.2 up
elif [ "$1" = "12345" ]; then
	config3052 12345
	ifconfig eth2 up
	ifconfig eth2 down
	ifconfig eth2 up
	vconfig add eth2 1
	vconfig add eth2 2
	vconfig add eth2 3
	vconfig add eth2 4
	vconfig add eth2 5
	ifconfig eth2.1 up
	ifconfig eth2.2 up
	ifconfig eth2.3 up
	ifconfig eth2.4 up
	ifconfig eth2.5 up
elif [ "$1" = "L123" ]; then
	config3052 L123	
	ifconfig eth2 up
	ifconfig eth2 down
	ifconfig eth2 up
	vconfig add eth2 1
	vconfig add eth2 2
	vconfig add eth2 3	
	ifconfig eth2.1 up
	ifconfig eth2.2 up
	ifconfig eth2.3 up
	
elif [ "$1" = "L1234" ]; then
	config3052 LLLLW
	ifconfig eth2 up
	ifconfig eth2 down
	ifconfig eth2 up
	vconfig add eth2 1
	vconfig add eth2 2
	ifconfig eth2.1 up
	ifconfig eth2.2 up	

elif [ "$1" = "L123" ]; then
	config3052 LLLLW
	ifconfig eth2 up
	ifconfig eth2 down
	ifconfig eth2 up
	vconfig add eth2 1
	vconfig add eth2 2
	ifconfig eth2.1 up
	ifconfig eth2.2 up		

	
elif [ "$1" = "GW" ]; then
	config3052 GW
else
	echo "unknown vlan type $2"
	echo ""
	usage $0
fi
