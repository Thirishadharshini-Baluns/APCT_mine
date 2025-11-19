#!/bin/bash

echo "*******************************************************************"
echo "--> Validating Camera IP address..."

# define die()
exit_gracefully() {
  sshpass -p $5 ssh -Y $4@$3 "bash -s" < $1/release/payload/.shutdown.sh $6
  echo "Execution Terminated !!!!"
  exit 0
}

# set trap and call die()
trap 'exit_gracefully' 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15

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
	cp -r $1/src/config_files $1/release/payload/
	rm -r $1/release/payload/.essentials/user_lib/
	cp -r $1/src/user_lib $1/release/payload/.essentials/
	
	# checking the connectivity with the Camera
	sshpass -p $5 ssh -q $4@$3 exit
	if [ $? -eq 0 ]; then
	  echo "--> Preparing to Load required files...."
	  
    # verifying current project release version with the version of files present in the Camera
    var=$(cat $1/src/README | grep -m 1 Release_Version | cut -d ":" -f 2)
    sshpass -p $5 ssh -Y $4@$3 "bash -s" < $1/tools/.check_release_version.sh $var
    if [ $? -eq 0 ]; then
	    # Loading files to Camera
		  sshpass -p $5 scp -r $1/release/payload/.essentials/ $4@$3:/home/$4
		  sshpass -p $5 scp -r $1/release/payload/config_files/ $4@$3:/home/$4
	    # Executing the script which copies and loades the files to the appripriate location inside the camera
	    chmod +x $1/release/payload/.load.sh
	    sshpass -p $5 ssh -Y $4@$3 "bash -s" < $1/release/payload/.load.sh $6

	    # checking whether the Application is Loaded successfully
	    if [ $? -eq 0 ]; then
        echo "--> Application Successfully Loaded, Restart the Camera :)"
	      echo "*******************************************************************"
	    else
	      echo "--> Encountered an Error while Loading the Application :("
	      echo "*******************************************************************"
	      exit -3
	    fi
		  
		else
      echo "--> Release version of files present in the Camera is not the same as the Current Project version"
  	  echo "--> Do Flash_Camera and then try Uploading the Application"
	   echo "*******************************************************************"
  	  exit -1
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
