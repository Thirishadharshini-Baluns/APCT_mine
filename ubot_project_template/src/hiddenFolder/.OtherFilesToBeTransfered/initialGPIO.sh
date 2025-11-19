#!/bin/bash
function setDirection() {
    cd /sys/kernel/debug/asus-nb-wmi
    echo 0x00010004 > method_id
    echo 0x00 > dev_id
    cat call
    echo 0x00010004 > method_id
    echo 0x01 > dev_id
    cat call
}

setDirection