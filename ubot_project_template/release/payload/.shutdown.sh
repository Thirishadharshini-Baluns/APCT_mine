#!/bin/bash
# This script copies shuts down the application (gracefully if possible)

# Finding the PID of the running application and stopping(killing) it
PID=`ps -eaf | grep UBOT_APP | grep -v grep | awk '{print $2}'`
if [[ "" !=  "$PID" ]]; then
  echo "--> Stopping Already Running Application $PID"
  sleep 0.5
  echo ubilinux |sudo -S kill -15 $PID
  sleep 5
  if ps -p $PID > /dev/null
  then
	  echo ubilinux |sudo -S killall -9 UBOT_APP
	  echo "forcing APP to exit"
  fi
fi

exit 0
