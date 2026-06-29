#!/bin/sh

#############################################################################
#usage:
#	version_upgrade_auto_add.sh str
# 
#############################################################################

ECHO=/bin/echo
CFGFILE=/root/time_version_upgrade_tid.cfg

NAME=TIME_VERSION_UPGRADE
TIME=$1

TDAY=`echo "$TIME" | cut -f1 -d';'`
TMIN=`echo "$TIME" | cut -f2 -d';'`

timer_add.sh "$TDAY" "$TMIN" "wys version_upgrade_auto restart" "echo"
TIMERID=$?

echo "$NAME=$TIMERID" >>$CFGFILE


exit 0