#!/bin/bash
function getLevel00() {
    cd /sys/kernel/debug/asus-nb-wmi
    echo 0x00010001 > method_id
    echo 0x00 > dev_id
    cat call
}

function setLevel00Low() {
    cd /sys/kernel/debug/asus-nb-wmi
    echo 0x00010002 > method_id
    echo 0x000000 > dev_id
    cat call
    /home/ubilinux/.digitalIO/dio1ON.sh
}

function setLevel00High() {
    cd /sys/kernel/debug/asus-nb-wmi
    echo 0x00010002 > method_id
    echo 0x010000 > dev_id
    cat call

}
advancedPCT="Advanced PCT"
ubot="UBOT_APP"
old_status=false
new_status=false

while true; do

    if pgrep "$advancedPCT" > /dev/null; then
        echo "$advancedPCT is running."
        if pgrep "$ubot" > /dev/null; then
            echo "$ubot is running."
            new_status=true
        else
            echo "$ubot is not running."
            new_status=false
        fi
    else
        echo "$advancedPCT is not running."
        new_status=false
    fi

    if [ "$old_status" != "$new_status" ]; then
        old_status="$new_status"
        if [ "$old_status" = true ]; then
            echo "Setting High"
            setLevel00High
        else
            echo "Setting Low"
            setLevel00Low
        fi
    fi
    sleep 1

done
