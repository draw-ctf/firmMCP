#!/bin/sh

#############################################################################
#usage:
#	filter_upgrade_add.sh str
# 
#############################################################################

ECHO=/bin/echo
CFGFILE=/root/time_filter_upgrade_tid.cfg

NAME=TIME_FILTER_UPGRADE
TIME=$1
URL=$2

TDAY=`echo "$TIME" | cut -f1 -d';'`
TMIN=`echo "$TIME" | cut -f2 -d';'`

timer_day_add.sh "$TDAY" "$TMIN" "wys wget download \"$URL\"" "echo"
TIMERID=$?

echo "$NAME=$TIMERID" >>$CFGFILE


exit 0