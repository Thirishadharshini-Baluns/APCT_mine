#!/bin/bash

echo "*******************************************************************"
echo "--> Preparing Install...."

if [ "$#" -ne 2 ]; then
  echo "--> Illegal number of parameters"
  echo "--> usage: installer_xxx.bsx <IP_address_of_Camera> <USER_to_login_Camera>"
  echo "*******************************************************************"
  exit 2
else
  echo "--> Validating Camera IP address..."

  # Validating given IP address
  if [[ $1 =~ ^[0-9]+\.[0-9]+\.[0-9]+\.[0-9]+$ ]]; then
    echo "--> Valid :)"
  else
    echo "--> Invalid IP address"
    echo "--> Installation Failed :("
    echo "*******************************************************************"
    exit 3
  fi

  echo ">"
  echo "--> Extracting Payload...."
  echo ">>>>>>>>>>>>>>>>>>>>>>>>>>"
  
  export TMPDIR=`mktemp -d /tmp/selfextract.XXXXXX`

  ARCHIVE=`awk '/^__ARCHIVE_BELOW__/ {print NR + 1; exit 0; }' $0`

  tail -n+$ARCHIVE $0 | tar xzv -C $TMPDIR
  if [ $? -eq 0 ]; then
    echo "--> Loading files to the Camera...."
  else
    echo "--> Failed to extract Payload :("
    echo "*******************************************************************"
    exit -2
  fi
  
  CDIR=`pwd`
  cd $TMPDIR

  echo "removing the host from known list"
  ssh-keygen -f "/home/$USER/.ssh/known_hosts" -R $1	2>/dev/null

  scp -r release/payload/.essentials/ $2@$1:/home/$2
  scp -r release/payload/config_files/ $2@$1:/home/$2/.config_files
  scp -r release/payload/ubot_webgui/ $2@$1:/home/$2/.ubot_webgui/
  if [ $? -eq 0 ]; then
    echo "--> Files successfully Loaded"
  else
    echo "--> File not found or Not able to connect to the Camera :("
    echo "*******************************************************************"
    exit -2
  fi

  chmod +x release/payload/.install.sh

  ssh $2@$1 "bash -s" < release/payload/.install.sh
  if [ $? -eq 0 ]; then
    echo "--> Installation Completed Successfully :)"
    echo "*******************************************************************"
  else
    echo "--> Installation Failed, Unknown Error :("
    echo "*******************************************************************"
    exit -2
  fi

  cd $CDIR
  rm -rf $TMPDIR

exit 0
fi

__ARCHIVE_BELOW__
