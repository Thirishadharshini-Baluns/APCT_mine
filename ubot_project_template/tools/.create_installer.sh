#!/bin/bash

echo "*******************************************************************"
echo "--> Preparing to Create Installer...."

# checking whether version number is given as input
if [ -z "$3" ]; then
  echo "--> Invalid Version/Reference ID"
  echo "--> Failed to Create an Installer :("
  echo "*******************************************************************"
  exit 0
fi  

cd $1
if [ $? -eq 0 ]; then
  echo "--> Creating the Payload...."

  # cleaning up the release folder
  rm -r $1/release/payload/config_files/
  rm -r $1/release/payload/.essentials/user_lib

  # copying the latest files to the release folder
  echo "--> Adding Dependencies"
  cp $1/Debug/$2 $1/release/payload/.essentials/  2>/dev/null
  if [ $? -ne 0 ]; then
  	echo "--> APP is not build properly. $2 file not found. Upload failed"
  	echo "*******************************************************************"
  	exit -1
  fi
  cp $1/src/application_configurations.xml $1/release/payload/.essentials/
  cp $1/src/camera_name $1/release/payload/.essentials/hostname_nuera
  rm $1/release/payload/.essentials/.release_version
  release=$(cat $1/src/README | grep -m 1 Release_Version | cut -d ":" -f 2)
  echo $release >> $1/release/payload/.essentials/.release_version
  cp -r $1/src/config_files release/payload/
  cp -r $1/src/user_lib release/payload/.essentials/

  # compressing the payload (which has to be attached to the installer)
  tar -Pcf $4/$3.tar release/payload
  gzip $4/$3.tar
  if [ $? -eq 0 ]; then
    echo "--> Attaching the Payload to the Installer...."

    # attaching the payload to the decompression script for creating the installer
    cat $1/tools/.decompression_script.sh $4/$3.tar.gz > $4/$3.bsx
    if [ $? -eq 0 ]; then
      chmod +x $4/$3.bsx
      rm $4/$3.tar.gz
      echo "--> Installer: $3.bsx, has been Created Successfully @ $4 :)"
      echo "*******************************************************************"

    else
      rm $4/$3.tar
      echo "--> Encountered an Error while Creating Installer: $?  :("
      echo "*******************************************************************"
      exit -3
    fi

  else
    rm $4/$3.tar
    echo "--> Installer: $3, already Exists :("
    echo "*******************************************************************"
    exit -2
  fi

else
  echo "--> Directory $1, doesn't Exists :("
  echo "*******************************************************************"
  exit -1
fi

exit 0
