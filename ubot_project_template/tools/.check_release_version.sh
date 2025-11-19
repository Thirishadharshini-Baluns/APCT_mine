#!/bin/bash

echo "--> Checking for the release version"

# getting the current versionn of files present in the Camera
camera_release=$( cat /home/$USER/.release_version | grep -m 1 v)


# printing version information
echo "--> Camera Release Version  : $camera_release"
echo "--> Project Release Version : $1"

# comparing the versions
if [ "$camera_release" = "$1" ]; then
	exit 0
fi

exit 5
