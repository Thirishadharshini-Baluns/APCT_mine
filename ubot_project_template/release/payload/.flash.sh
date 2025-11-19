#!/bin/bash
# This script does a fresh installation of all the files to the target

# Finding the PID of the running application and stopping(killing) it
PID=`ps -eaf | grep UBOT_APP | grep -v grep | awk '{print $2}'`
if [[ "" !=  "$PID" ]]; then
  echo "--> Stopping Already Running Application $PID"
  sleep 0.5
  echo ubilinux |sudo -S kill -15 $PID
  echo ubilinux |sudo -S killall -9 python
  sleep 3
  if ps -p $PID > /dev/null
	then
		echo ubilinux |sudo -S killall -9 UBOT_APP
		echo "forcing APP to exit"
  fi
fi

echo ubilinux |sudo -S killall -9 python

# cleaning up
rm -r /home/ubilinux/web_server/
rm -r /home/ubilinux/results/status.log
rm .main.sh
# Copying the relevant files to the appropriate folders
echo "Loading the app and the supporting files..."
mv /home/ubilinux/.ubot_webgui/ /home/ubilinux/web_server/
cp /home/ubilinux/.essentials/system_configurations.xml /home/ubilinux/
cp /home/ubilinux/.essentials/application_configurations.xml /home/ubilinux/
cp /home/ubilinux/.essentials/UBOT_APP /home/ubilinux/
cp /home/ubilinux/.essentials/.release_version /home/ubilinux/
cp /home/ubilinux/.essentials/main.sh /home/ubilinux/.main.sh
echo ubilinux |sudo -S cp /home/ubilinux/.essentials/hostname_ubot /etc/hostname
echo ubilinux |sudo -S cp /home/ubilinux/.essentials/default_interfaces /etc/network/interfaces
cp -r /home/ubilinux/.essentials/debug_tools/ /etc/
#cp -r /home/ubilinux/.essentials/wifi_rs9113/ /etc/
cp -r /home/ubilinux/.essentials/user_lib/ /home/ubilinux/ 2>/dev/null
#cp /home/ubilinux/.essentials/startup.sh /etc/init.d/
#chmod +x /etc/init.d/startup.sh
#cp /home/ubilinux/.essentials/update-rc.d /usr/sbin/
#chmod +x /usr/sbin/update-rc.d
#update-rc.d startup.sh defaults  2>/dev/null

# Giving suitable permission to the script and application
chmod +x /home/ubilinux/.main.sh
chmod +x /home/ubilinux/UBOT_APP
chmod +x /home/ubilinux/web_server/run_serv.py
#chmod -R +x /etc/wifi_rs9113/

# creating a directory for storing the results (if it is not already present)
mkdir -p /home/ubilinux/results/
mkdir -p /home/ubilinux/config_files/

echo "--> Cleaning up..."
rm -r /home/ubilinux/.essentials/

exit 0
