#!/bin/bash

echo "*******************************************************************"
echo "--> Preparing to Export..."

# Compiling necessary files
cp $1/Debug/$2 $1/release/payload/.essentials/  2>/dev/null
if [ $? -ne 0 ]; then
	echo "--> APP is not build properly. $2 file not found. Uploda failed"
	echo "*******************************************************************"
	exit -1
fi
cp $1/src/application_configurations.xml $1/release/payload/.essentials/
cp $1/src/camera_name $1/release/payload/.essentials/hostname_nuera
rm $1/release/payload/.essentials/.release_version
release=$(cat $1/src/README | grep -m 1 Release_Version | cut -d ":" -f 2)
echo $release >> $1/release/payload/.essentials/.release_version
cp -r $1/src/config_files $1/release/payload/
rm -r $1/release/payload/.essentials/user_lib/
cp -r $1/src/user_lib $1/release/payload/.essentials/

echo "--> Exporting the Application..."
cd $4
tar -czvf $3.tar.gz -C $1/release/payload ./.essentials -C $1/release/payload ./config_files # 2>/dev/null
if [ $? -ne 0 ]; then
  echo "--> Encountered a problem while compressing the files"
  echo "*******************************************************************"
  exit -1
fi

echo ""
echo "--> Appication Successfully exported to $3.tar.gz @ $4"
echo "*******************************************************************"
