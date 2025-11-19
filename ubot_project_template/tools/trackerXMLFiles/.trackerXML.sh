#!/bin/bash

# Define file paths for application_configurations.xml
oldAppFile="/home/ubilinux/.diffXML/application_configurations_old.xml"
newAppFile="/home/ubilinux/application_configurations.xml"
newAppCopy="/home/ubilinux/.diffXML/application_configurations_copy.xml"
outputAppFile="/home/ubilinux/.diffXML/appDiff.log"

# Define file paths for system_configurations.xml
oldSysFile="/home/ubilinux/.diffXML/system_configurations_old.xml"
newSysFile="/home/ubilinux/system_configurations.xml"
newSysCopy="/home/ubilinux/.diffXML/system_configurations_copy.xml"
outputSysFile="/home/ubilinux/.diffXML/sysDiff.log"

# Folder where new copies and output files will be placed
folderPath="/home/ubilinux/.diffXML"

# Check if the folder exists, create it if it doesn't
if [ ! -d "$folderPath" ]; then
    mkdir -p "$folderPath"
fi

# Function to compare and update files
compare_and_update() {
    local oldFile=$1
    local newFile=$2
    local newCopy=$3
    local outputFile=$4

    # Check if the old file doesn't exist
    if [ ! -f "$oldFile" ]; then
        # Copy the new file to the old file's location
        cp "$newFile" "$oldFile"
    fi

    # Copy the new file to a new location for comparison
    cp "$newFile" "$newCopy"

    # Use diff to compare the old file with the new copy and check for differences
    if diff "$oldFile" "$newCopy" >/dev/null; then
        echo "No differences found in $(basename "$newFile")."
    else
        # If differences are found, append the timestamp and diff output to the outputFile
        echo "$(basename "$newFile") || $(date)" >>"$outputFile"
        diff "$oldFile" "$newCopy" >>"$outputFile"
        echo " " >>"$outputFile"
        cp "$newCopy" "$oldFile"
    fi
}

# Compare and update application configurations
compare_and_update "$oldAppFile" "$newAppFile" "$newAppCopy" "$outputAppFile"

# Compare and update system configurations
compare_and_update "$oldSysFile" "$newSysFile" "$newSysCopy" "$outputSysFile"

###################################################################################

occupiedSpace=$(df --output=pcent / | tail -n 1 | awk '{print $1+0}')

# Check if the oldest folder was successfully found
if [ "$occupiedSpace" -gt "95" ]; then
    cd /home/ubilinux/data/NG/

    # Find the oldest folder
    oldest_folder=$(for dir in */; do
        echo "$(stat -c '%W %n' "$dir")"
    done | sort -n | awk 'NR==1{print $2}')

    echo "The oldest folder is: $oldest_folder"

    if [ -n "$oldest_folder" ]; then
        rm -rf "$oldest_folder"
    else
        echo "Error: No oldest folder found or variable is empty."
    fi

    cd /home/ubilinux

    echo "Deleted Files"
else
    echo "Occupied Space: $occupiedSpace"
    # Handle the case where no folder was found or creation times are unsupported
fi

##########################################################################################
