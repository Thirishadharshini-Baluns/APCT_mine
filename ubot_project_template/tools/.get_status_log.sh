#!/bin/bash

echo "*******************************************************************"
echo "--> Preparing to Load Application to Camera..."
echo "--> Validating Camera IP address..."

# Validating given IP address
if [[ $1 =~ ^[0-9]+\.[0-9]+\.[0-9]+\.[0-9]+$ ]]; then
  echo "--> Valid :)"

	# updating known hosts list
  ssh-keygen -f "/home/$USER/.ssh/known_hosts" -R $1	2>/dev/null 
	# checking the connectivity with the Camera
	sshpass -p $3 ssh -q $2@$1 exit
	if [ $? -eq 0 ]; then
    echo "--> Reading Execution status and Error Info..."
    sshpass -p $3 ssh -Y $2@$1 "touch /home/$2/.script.log"
    sshpass -p $3 ssh -Y $2@$1 "tail -f /home/$2/.script.log"
    if [ $? -ne 0 ]; then
      echo "*** Exit ********************"
      exit 0
    fi
	else
	  echo "--> Not able to connect to the Camera :("
	  echo "*******************************************************************"
	  exit -2
	fi
  
else
  echo "--> Invalid IP address :("
  echo "*******************************************************************"
  exit -1
fi

exit 0
