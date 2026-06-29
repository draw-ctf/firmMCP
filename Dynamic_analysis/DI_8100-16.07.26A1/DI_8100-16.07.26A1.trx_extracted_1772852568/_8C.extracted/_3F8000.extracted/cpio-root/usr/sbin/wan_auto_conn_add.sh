#!/bin/sh

#############################################################################
#usage:
#	wan_auto_conn_add.sh iface time
# 
#############################################################################

ECHO=/bin/echo
CFGFILE=/root/wan_auto_conn_tid.cfg

IFACE=$1
NAME=iface_$1
TIME=$2

TWDAY=`echo "$TIME" | cut -f1 -d';'`
TMIN=`echo "$TIME" | cut -f2 -d';'`

timer_add.sh "$TWDAY" "$TMIN" "service wan restart $IFACE" "echo"
TIMERID=$?
echo "$NAME=$TIMERID" >>$CFGFILE

exit 0