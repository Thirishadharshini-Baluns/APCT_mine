#!/bin/bash
#Power Down The Digital IO
systemctl stop digitalIOCheck.service 
cd /sys/kernel/debug/asus-nb-wmi
echo 0x00010002 > method_id
echo 0x000000 > dev_id
cat call
/home/ubilinux/.digitalIO/dio1OFF.sh
