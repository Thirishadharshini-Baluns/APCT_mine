#!/bin/bash
cd /sys/kernel/debug/asus-nb-wmi
echo 0x00010002 > method_id
echo 0x000001 > dev_id
cat call
exit