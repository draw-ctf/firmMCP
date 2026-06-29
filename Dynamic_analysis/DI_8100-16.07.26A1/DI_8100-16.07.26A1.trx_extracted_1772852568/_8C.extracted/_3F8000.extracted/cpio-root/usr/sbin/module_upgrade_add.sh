#!/bin/sh

#############################################################################
#usage:
#	module_upgrade_add.sh str
# 
#############################################################################

ECHO=/bin/echo
CFGFILE=/root/time_module_upgrade_tid.cfg

NAME=TIME_MODULE_UPGRADE
TIME=$1
URL=$2

TDAY=`echo "$TIME" | cut -f1 -d';'`
TMIN=`echo "$TIME" | cut -f2 -d';'`

timer_day_add.sh "$TDAY" "$TMIN" "wys module_upgrade_auto restart" "echo"
TIMERID=$?

echo "$NAME=$TIMERID" >>$CFGFILE


exit 0