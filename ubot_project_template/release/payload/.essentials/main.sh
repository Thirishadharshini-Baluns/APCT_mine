#!/bin/bash

# checking for new application package
if [ -f /home/ubilinux/config_files/*.gz ]; then 
  echo "new application is available" >> /home/ubilinux/results/status.log
  echo ubilinux |sudo -S rm -r /etc/tmp_tar/
  echo ubilinux |sudo -S mkdir /etc/tmp_tar/
  sleep 1  
  cd /etc/tmp_tar/
  echo ubilinux |sudo -S tar -xvf /home/ubilinux/config_files/*.tar.gz --warning=no-timestamp
  sleep 5
  echo ubilinux |sudo -S rm -f /home/ubilinux/config_files/*.tar.gz
  camera_release=$( cat /home/ubilinux/.release_version | grep -m 1 v )
  new_release=$( cat .essentials/.release_version | grep -m 1 v )
  echo "camera_release:" $camera_release >> /home/ubilinux/results/status.log
  echo "new_release:" $new_release >> /home/ubilinux/results/status.log
  # comparing the versions
  if [ "$camera_release" = "$new_release" ]; then
    cp .essentials/UBOT_APP /home/ubilinux/
    cp -r .essentials/user_lib /home/ubilinux/

    cp .essentials/application_configurations.xml /home/ubilinux/
    cp -r config_files/ /home/ubilinux/
    cp .essentials/main.sh /home/ubilinux/.main.sh
    chmod +x /home/ubilinux/UBOT_APP
    echo ubilinux |sudo -S cp .essentials/hostname_ubot /etc/hostname
    sleep 2  
    echo "############  Application updated  #############" >> /home/ubilinux/results/status.log
  else
    echo "######## Error Updating the Application ########" >> /home/ubilinux/results/status.log
  fi
fi

# Initiating the Web Server
cd /home/ubilinux/web_server/
 echo ubilinux |sudo -S nice -n -3 python run_serv.py &

#wait until file is created
while [ ! -f "/sys/class/gpio/export" ]; do sleep 0.1 ; done
echo 21 > /sys/class/gpio/export
while [ ! -f "/sys/class/gpio/gpio21/direction" ]; do sleep 0.1; done
echo out > /sys/class/gpio/gpio21/direction
echo 20 > /sys/class/gpio/export
while [ ! -f "/sys/class/gpio/gpio21/direction" ]; do sleep 0.1; done
echo out > /sys/class/gpio/gpio20/direction


# exporting the library paths including the user_lib present in /home/root/
cd /home/ubilinux/
export LD_LIBRARY_PATH=/usr/local/lib:/usr/lib:/home/ubilinux/user_lib:/opt/pylon5/lib64
# starting the application
nice -n -10 /home/ubilinux/UBOT_APP &
i=0

echo started $i>.restartevent
while [ true ]
do
test=`cat .shutdown`
if [ $test = 777 ]
then
echo restarting the application
echo ubilinux |sudo -S killall -9 UBOT_APP
nice -n -10 /home/ubilinux/UBOT_APP &
i=$(($i+1))
echo restarted $i >>.restartevent
fi
echo Runing..
sleep 1
done

exitcode=$?

# logging the exit code
echo "exit code: $exitcode"  >> /home/ubilinux/results/status.log
echo "***********************************" >> /home/ubilinux/results/status.log

exit 0

