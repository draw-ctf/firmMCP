#!/bin/sh

#############################################################################
#usage:
#	time_version_upgrade_add.sh time url
# 
#############################################################################

ECHO=/bin/echo
CFGFILE=/root/time_version_upgrade_tid.cfg

NAME=TIME_VERSION_UPGRADE
TIME=$1
URL=$2

TDAY=`echo "$TIME" | cut -f1 -d';'`
TMIN=`echo "$TIME" | cut -f2 -d';'`

timer_add.sh "$TDAY" "$TMIN" "wys version_upgrade \"$URL\" \"1\"" "echo"
TIMERID=$?

echo "$NAME=$TIMERID" >>$CFGFILE


exit 0