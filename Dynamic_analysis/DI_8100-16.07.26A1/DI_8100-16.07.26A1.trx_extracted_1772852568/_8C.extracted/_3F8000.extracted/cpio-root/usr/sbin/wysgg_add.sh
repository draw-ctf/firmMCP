#!/bin/sh

#############################################################################
#usage:
#	guanggao_add.sh str
# 
#############################################################################

ECHO=/bin/echo
CFGFILE=/root/guanggao_tid.cfg

NAME=guanggao
TIME=$1

TWDAY=`echo "$TIME" | cut -f1 -d';'`
TMIN=`echo "$TIME" | cut -f2 -d';'`

timer_add.sh "$TWDAY" "$TMIN" "wys gg clear" "echo"
TIMERID=$?

echo "$NAME=$TIMERID" >>$CFGFILE


exit 0