#!/bin/bash

echo "*******************************************************************"
echo "--> Preparing to Download Files from Camera..."
echo "--> Validating Camera IP address..."

# Validating given IP address
if [[ $1 =~ ^[0-9]+\.[0-9]+\.[0-9]+\.[0-9]+$ ]]; then
  echo "--> Valid :)"

  ssh-keygen -f "/home/$USER/.ssh/known_hosts" -R $1	2>/dev/null
  # checking the connectivity with the Camera
  if [ $? -eq 0 ]; then
    sshpass -p $2 scp -r $2@$1:/home/$2/results/ $4/$5  2>/dev/null
    # checking whether the files are downloaded successfully
    if [ $? -eq 0 ]; then
      if [ $6 = "Y" ] || [ $6 = "y" ]; then
        echo "--> Cleaning up results folder..."
	      sshpass -p $3 ssh -Y $2@$1 "rm -f /home/$2/results/*"
      fi
      echo "--> Files Downloaded Successfully :)"
      echo "*******************************************************************"
  
    else
      echo "--> Encountered an Error while Downloading Files :("
      echo "*******************************************************************"
      exit -3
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
