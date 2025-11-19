#!/bin/bash
# This script copies the application and the relevant scripts and files to corresponding folder and then starts the application

# Finding the PID of the running application and stopping(killing) it

shutdown_app() {
  PID=`ps -eaf | grep UBOT_APP | grep -v grep | awk '{print $2}'`
  if [[ "" !=  "$PID" ]]; then
    echo "--> Stopping Already Running Application $PID"
    sleep 0.5
    echo ubilinux |sudo -S kill -15 $PID
    sleep 1
    rm /home/ubilinux/.script.log 2>/dev/null
    sleep 3
    if ps -p $PID 2>/dev/null
    then
	    echo ubilinux |sudo -S killall -9 UBOT_APP
	    echo "forcing APP to exit"
    fi
  fi
  sleep 1
}

# define die()
exit_gracefully() {
  shutdown_app
  echo "Execution Terminated !!!!"
  exit 0
}

# set trap and call die()
trap 'exit_gracefully' 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15

shutdown_app

echo "--> Loading files..."

# Copying the relevant files to the appropriate folders
cp /home/ubilinux/.essentials/UBOT_APP /home/ubilinux/
cp /home/ubilinux/.essentials/application_configurations.xml /home/ubilinux/
cp -r /home/ubilinux/.essentials/user_lib/ /home/ubilinux/ 2>/dev/null

# Giving suitable permission to the script and application
chmod +x .main.sh 2>/dev/null
chmod +x UBOT_APP

# Cleaning up
echo "--> Cleaning up..."
rm -r /home/ubilinux/.essentials/

# exporting the library paths including the user_lib present in /home/root/
export LD_LIBRARY_PATH=/usr/local/lib:/usr/lib:/home/ubilinux/user_lib

if [ $1 = "Y" ] || [ $1 = "y" ]; then
  echo "--> Initiating Application..."
  nice -n -10 /home/ubilinux/UBOT_APP > /home/ubilinux/.script.log &
fi
echo "*** Done ********************"

exit 0
