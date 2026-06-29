#!/bin/sh

#############################################################################
#usage:
#	shibie_fbr_check_add.sh str
# 
#############################################################################

ECHO=/bin/echo
CFGFILE=/root/shibie_fbr_check_tid.cfg

NAME=shibie_fbr_check
TIME=$1

TWDAY=`echo "$TIME" | cut -f1 -d';'`
TMIN=`echo "$TIME" | cut -f2 -d';'`

timer_add.sh "$TWDAY" "$TMIN" "wys shibie_fbr_check restart" "echo"
TIMERID=$?

echo "$NAME=$TIMERID" >>$CFGFILE


exit 0