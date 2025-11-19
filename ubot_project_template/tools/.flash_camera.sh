#!/bin/bash

echo "*******************************************************************"
echo "--> Preparing to Load Application to Camera..."
echo "--> Validating Camera IP address..."
sleep 1

# Validating given IP address
if [[ $3 =~ ^[0-9]+\.[0-9]+\.[0-9]+\.[0-9]+$ ]]; then
  echo "--> Valid :)"

	# verifying the connection with the Camera
  ssh-keygen -f "/home/$USER/.ssh/known_hosts" -R $3	2>/dev/null

  # Compiling necessary files
  cp $1/Debug/$2 $1/release/payload/.essentials/  2>/dev/null
  if [ $? -ne 0 ]; then
  	echo "--> APP is not build properly. $2 file not found. Upload failed"
  	echo "*******************************************************************"
  	exit -1
  fi
  cp $1/src/application_configurations.xml $1/release/payload/.essentials/
  cp $1/src/camera_name $1/release/payload/.essentials/hostname_ubot
  rm $1/release/payload/.essentials/.release_version
  release=$(cat $1/src/README | grep -m 1 Release_Version | cut -d ":" -f 2)
  echo $release >> $1/release/payload/.essentials/.release_version
  cp -r $1/src/config_files $1/release/payload/
  rm -r $1/release/payload/.essentials/user_lib/
  cp -r $1/src/user_lib $1/release/payload/.essentials/
  
  # checking the connectivity with the Camera
  sshpass -p $5 ssh -q $4@$3 exit
  if [ $? -eq 0 ]; then
    supported_os=$(cat $1/src/README | grep -m 1 Supported_UBOT_OS | cut -d ":" -f 2-6)
    sshpass -p $5 ssh -Y $4@$3 "bash -s" < $1/tools/.check_os_version.sh $supported_os
    if [ $? -eq 0 ]; then    
      echo "--> Compatible"
      echo "--> FlashCamera is in progress...."
      # checking the connectivity with the Camera
    	sshpass -p $5 scp -r $1/release/payload/.essentials $4@$3:/home/$4
    	sshpass -p $5 scp -r $1/release/payload/ubot_webgui $4@$3:/home/$4/.ubot_webgui
    	sshpass -p $5 scp -r $1/release/payload/config_files/ $4@$3:/home/$4/

		  echo "--> Setting up the camera..."
      # Executing the script which copies and loads the files to the appripriate location inside the camera
      chmod +x $1/release/payload/.flash.sh
      sshpass -p $5 ssh $4@$3 "bash -s" < $1/release/payload/.flash.sh 2>/dev/null

      # checking whether the Application is Loaded successfully
      if [ $? -eq 0 ]; then
        echo "--> Camera is ready for loading Application"
        echo "*******************************************************************"
    
      else
        echo "--> Encountered an Error :("
        echo "*******************************************************************"
        exit -3
      fi
      
    else
      echo "--> Incompatible OS version :("
      echo "*******************************************************************"
     exit -2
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
