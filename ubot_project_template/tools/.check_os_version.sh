#!/bin/bash

echo "--> Checking for OS compatibility"

# getting the current versionn of files present in the Camera
os_rv=$( uname -rv | tr ' ' '_' )

# printing version information
echo "--> Camera OS   : $os_rv"
echo "--> Supported OS: $1"

# comparing the versions
if [ "$os_rv" = "$1" ]; then
	exit 0
fi

exit 5
