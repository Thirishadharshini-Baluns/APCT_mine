# /bin/bash
cd /home/ubilinux/webgui
count=`wc -c /home/saravana/config/application_configurations.xml | awk '{print $1}'`
if [ $count  -lt 4000 ]
then
cp /home/saravana/config/application_configurations_bkp.xml /home/saravana/config/application_configurations.xml
chmod 777 /home/saravana/config/application_configurations.xml
fi

count=`wc -c /home/saravana/config/system_configurations.xml | awk '{print $1}'`
if [ $count  -lt 10000 ]
then
cp /home/saravana/config/system_configurations_bkp.xml /home/saravana/config/system_configurations.xml
chmod 777 /home/saravana/config/system_configurations.xml
fi
export LD_LIBRARY_PATH=/usr/local/lib:/usr/lib:/opt/pylon5/lib64
echo 26 > /sys/class/gpio/export
echo out > /sys/class/gpio/gpio26/direction

echo ubilinux |sudo -S python run_serv.py &
cd /home/ubilinux
echo ubilinux |sudo -S /home/ubilinux/Basler_final

