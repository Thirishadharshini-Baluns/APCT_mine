#!/bin/bash
###############################################################################################################################
# Created on: 10 May 2019, Created By: Saravana
###############################################################################################################################
# arg1 - application_configuration.xml
# arg2 - app_constants.hpp
# arg3 - app_variables.hpp
# arg4 - app_config.cpp

# usage: ./script.sh application_configurations.xml app_constants.hpp app_variables.hpp app_config.cpp
# This script will generate the corresponding files in the same folder using node varaibles from application_configuration.xml
###############################################################################################################################

if [ "$#" -ne 1 ]; then
  echo "usage: ./script.sh <project_path>"
  exit -1
fi

ip_app_config_xml=$1/src/application_configurations.xml
ip_app_constants_hpp=$1/tools/.src_app_files/app_constants.hpp
ip_app_variables_hpp=$1/tools/.src_app_files/app_variables.hpp
ip_app_configs_cpp=$1/tools/.src_app_files/app_config.cpp
op_app_constants_hpp=$1/src/application_configurations/app_constants.hpp
op_app_variables_hpp=$1/src/application_configurations/app_variables.hpp
op_app_configs_cpp=$1/src/application_configurations/app_config.cpp

cp -f $ip_app_constants_hpp $op_app_constants_hpp
cp -f $ip_app_variables_hpp $op_app_variables_hpp
cp -f $ip_app_configs_cpp $op_app_configs_cpp

echo ""
echo "Creating empty .tmp files..."
> ac_out1.tmp
> ac_process_app_cmd.src
> ac_update_app_variable.src
> ac_app_variables.src
> ac_app_constants.src
> qm_out1.tmp
> qm_process_app_cmd.src
> qm_update_app_variable.src
> qm_app_variables.src
> qm_app_constants.src
> ac_record_app_var.src
> qm_record_app_var.src

echo "Parsing app_configs and quick_menu sections individually..."
app_version=$(cat $ip_app_config_xml | grep APP_VERSION: | cut -d ":" -f2 | cut -d " " -f1)
xmllint --xpath //app_configs $ip_app_config_xml>ac_section.tmp
xmllint --xpath //quick_menu $ip_app_config_xml>qm_section.tmp
xmllint --xpath //roi_selection $ip_app_config_xml>roi_section.tmp

cat ac_section.tmp | grep -E 'id='| grep -v 'roi_' | sed -e 's/^[ \t]*//' > ac_out0.tmp
cat qm_section.tmp | grep -E 'id='| grep -v 'roi_' | sed -e 's/^[ \t]*//' > qm_out0.tmp
cat roi_section.tmp | grep -E 'color=' | sed -e 's/^[ \t]*//' > roi_out0.tmp

ac_count=`wc -l ac_out0.tmp | cut -d " " -f1`
qm_count=`wc -l qm_out0.tmp | cut -d " " -f1`
roi_count=`wc -l roi_out0.tmp | cut -d " " -f1`
ind_count=`cat qm_section.tmp | grep 'status="indicator"' | wc -l`
echo "APP_VERSION:" $app_version
echo "APP_CONFIGS:"  $ac_count
echo "QUICK_MENU :"  $qm_count
echo "ROI_COUNT  :" $roi_count
echo "IND_COUNT  :" $ind_count

error=0

echo ""
echo "APP_CONFIGS section---------------------------------->"
for (( i=1; i<=$ac_count; i++ ))
do

name=`cat ac_out0.tmp | head -n$i | tail -n1 | cut -d " " -f1 | cut -d"<" -f2`
if [ -z "$name" ]; then
  error=$((error+1))
  echo "Not able to parse node/variable name" 1>&2
fi

status=`cat ac_out0.tmp | head -n$i | tail -n1 | awk -F 'status=' '{print $2}' | cut -d '"' -f2`
if [ -z "$status" ]; then
  error=$((error+1))
  echo "Not able to parse node/variable attribute >> status" 1>&2
fi

id=`cat ac_out0.tmp | head -n$i | tail -n1 | awk -F 'id=' '{print $2}' | cut -d '"' -f2`
if [ -z "$id" ]; then
  error=$((error+1))
  echo "Not able to parse node/variable attribute >> id" 1>&2
fi

type=`cat ac_out0.tmp | head -n$i | tail -n1 | awk -F 'type=' '{print $2}' | cut -d '"' -f2`
if [ -z "$type" ]; then
  error=$((error+1))
  echo "Not able to parse node/variable attribute >> type" 1>&2
fi

default=`cat ac_out0.tmp | head -n$i | tail -n1 | awk -F 'default=' '{print $2}' | cut -d '"' -f2`
if [ -z "$default" ]; then
  error=$((error+1))
  echo "Not able to parse node/variable attribute >> default" 1>&2
fi

# converting the lower case to UPPER CASE for defining constants
name_caps=`echo $name | cut --d "|" -f1 | tr '[:lower:]' '[:upper:']`

#App_constant creation
echo "#define "$name_caps $id >> ac_app_constants.src

case $type in
boolean)
data_type="bool"
echo $data_type $name "=" $default";" >> ac_app_variables.src
;;
integer|slider|dropdown|radio)
data_type="int"
echo $data_type $name "=" $default";" >> ac_app_variables.src
;;
float)
data_type="float"
echo $data_type $name "=" $default";" >> ac_app_variables.src
;;
uint)
data_type="unsigned int"
echo $data_type $name "=" $default";" >> ac_app_variables.src
;;
uint)
field3="unsigned int"
echo $field3 $field4 "=" $field5";" >> ac_app_variables.src
;;
string)
data_type="string"
echo "std::"$data_type $name "=" '"'$default'";' >> ac_app_variables.src
;;
button)
data_type="bool"
echo $data_type $name "= false;" >> ac_app_variables.src
;;
*)
data_type="int"
echo $data_type $name "=" $default";" >> ac_app_variables.src
;;
esac

echo "field[$i]:" $name_caps "|" $id "|" $data_type "|" $name "|" $default

#Process_app_command creation
if [ "$data_type" == "string" ]; then
    echo "case $name_caps: {
            std::string str(parameter_value);
            variable->$name = str;
            var_list[id] = variable->$name;
            SPRINT("$name_caps", variable->$name);
            break;
          }">>ac_process_app_cmd.src
    echo "variable_reference->$name = var_list[$name_caps];
          SPRINT(variable_reference->$name);">> ac_update_app_variable.src
    echo "var_list[$name_caps] = variable->$name;
          SPRINT("$name_caps", variable->$name);">>ac_record_app_var.src
else
  if [ "$type" == "button" ]; then
    echo "case $name_caps: {
            memcpy((char*) &variable->$name, parameter_value, app_cmd->param_size);
            SPRINT("$name_caps", variable->$name);
            break;
          }">>ac_process_app_cmd.src
  else
    echo "case $name_caps: {
            memcpy((char*) &variable->$name, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->$name);
            SPRINT("$name_caps", variable->$name);
            break;
          }">>ac_process_app_cmd.src
    echo "variable_reference->$name = get(var_list[$name_caps]);
          SPRINT(variable_reference->$name);">> ac_update_app_variable.src
    echo "var_list[$name_caps] = to_string_with_precision(variable->$name);
          SPRINT("$name_caps", variable->$name);">>ac_record_app_var.src
  fi
fi
done

echo ""
echo "QUICK_MENU section---------------------------------->"
for (( i=1; i<=$qm_count; i++ ))
do

name=`cat qm_out0.tmp | head -n$i | tail -n1 | cut -d " " -f1 | cut -d"<" -f2`
if [ -z "$name" ]; then
  error=$((error+1))
  echo "Not able to parse node/variable name" 1>&2
fi
echo "$name" > qm_1.tmp

id=`cat qm_out0.tmp | head -n$i | tail -n1 | awk -F 'id=' '{print $2}' | cut -d '"' -f2`
if [ -z "$id" ]; then
  error=$((error+1))
  echo "Not able to parse node/variable attribute >> id" 1>&2
fi

status=`cat ac_out0.tmp | head -n$i | tail -n1 | awk -F 'status=' '{print $2}' | cut -d '"' -f2`
if [ -z "$status" ]; then
  error=$((error+1))
  echo "Not able to parse node/variable attribute >> status" 1>&2
fi

type=`cat qm_out0.tmp | head -n$i | tail -n1 | awk -F 'type=' '{print $2}' | cut -d '"' -f2`
if [ -z "$type" ]; then
  error=$((error+1))
  echo "Not able to parse node/variable attribute >> type" 1>&2
fi

default=`cat qm_out0.tmp | head -n$i | tail -n1 | awk -F 'default=' '{print $2}' | cut -d '"' -f2`
if [ -z "$default" ]; then
  error=$((error+1))
  echo "Not able to parse node/variable attribute >> default" 1>&2
fi

# converting the lower case to UPPER CASE for defining constants
name_caps=`echo $name | cut --d "|" -f1 | tr '[:lower:]' '[:upper:']`

#App_constant creation
echo "#define "$name_caps $id>>qm_app_constants.src

case $type in
boolean)
data_type="bool"
echo $data_type $name "=" $default";" >> qm_app_variables.src
;;
integer|slider|dropdown|radio)
data_type="int"
echo $data_type $name "=" $default";" >> qm_app_variables.src
;;
float)
data_type="float"
echo $data_type $name "=" $default";" >> qm_app_variables.src
;;
uint)
data_type="unsigned int"
echo $data_type $name "=" $default";" >> qm_app_variables.src
;;
uint)
field3="unsigned int"
echo $field3 $field4 "=" $field5";" >> qm_app_variables.src
;;
string)
data_type="string"
echo "std::"$data_type $name "=" '"'$default'";' >> qm_app_variables.src
;;
button)
data_type="bool"
echo $data_type $name "= false;" >> qm_app_variables.src
;;
*)
data_type="int"
echo $data_type $name "=" $default";" >> qm_app_variables.src
;;
esac

echo "field[$i]:" $name_caps "|" $id "|" $data_type "|" $name "|" $default

#Process_app_command creation
if [ "$data_type" == "string" ]; then
    echo "case $name_caps: {
            std::string str(parameter_value);
            variable->$name = str;
            var_list[id] = variable->$name;
            SPRINT("$name_caps", variable->$name);
            break;
          }">>qm_process_app_cmd.src
    echo "variable_reference->$name = var_list[$name_caps];
          SPRINT(variable_reference->$name);">> qm_update_app_variable.src
    echo "var_list[$name_caps] = variable->$name;
          SPRINT("$name_caps", variable->$name);">>qm_record_app_var.src 
else
  if [ "$type" == "button" ]; then
    echo "case $name_caps: {
            memcpy((char*) &variable->$name, parameter_value, app_cmd->param_size);
            SPRINT("$name_caps", variable->$name);
            break;
          }">>qm_process_app_cmd.src
  else
    echo "case $name_caps: {
            memcpy((char*) &variable->$name, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->$name);
            SPRINT("$name_caps", variable->$name);
            break;
          }">>qm_process_app_cmd.src
    echo "variable_reference->$name = get(var_list[$name_caps]);
          SPRINT(variable_reference->$name);">> qm_update_app_variable.src
    echo "var_list[$name_caps] = variable->$name;
          SPRINT("$name_caps", variable->$name);">>qm_record_app_var.src 
  fi
fi
done

echo ""
echo "ROI_SECTION section"[ $i ]"---------------------------------->"
echo "" > roi.src
for (( i=1; i<=$roi_count; i++ ))
do

cat roi_out0.tmp | head -n$i | tail -n1 | cut -d " " -f1 | cut -d"<" -f2 > roi.tmp
tr '[:lower:]' '[:upper:]' < roi.tmp > roi1.tmp
value=$( cat roi1.tmp )
index=$(( $i - 1 ))
echo "field[$i]:" $value "|" $index
echo "#define "$value $index>>roi.src
done

#creating app_constants.hpp file
total_count=$(( $ac_count + $qm_count ))
echo "#define TOTAL_APP_VARIABLES" $total_count > 3.tmp
count=`wc -l $op_app_constants_hpp | cut -d " " -f1`
grep -B $count "// APP_CONSTANTS variable count section starts here" $op_app_constants_hpp > 1.tmp
grep -A $count "// APP_CONSTANTS variable count section ends here" $op_app_constants_hpp > 2.tmp
cat 1.tmp 3.tmp 2.tmp > $op_app_constants_hpp

echo "#define TOTAL_NO_OF_ROI" $roi_count > 3.tmp
count=`wc -l $op_app_constants_hpp | cut -d " " -f1`
grep -B $count "// APP_CONSTANTS ROI count section starts here" $op_app_constants_hpp > 1.tmp
grep -A $count "// APP_CONSTANTS ROI count section ends here" $op_app_constants_hpp > 2.tmp
cat 1.tmp 3.tmp 2.tmp > $op_app_constants_hpp

echo "#define TOTAL_INDICATORS" $ind_count > 3.tmp
count=`wc -l $op_app_constants_hpp | cut -d " " -f1`
grep -B $count "// APP_CONSTANTS indicators count section starts here" $op_app_constants_hpp > 1.tmp
grep -A $count "// APP_CONSTANTS indicators count section ends here" $op_app_constants_hpp > 2.tmp
cat 1.tmp 3.tmp 2.tmp > $op_app_constants_hpp

count=`wc -l $op_app_constants_hpp | cut -d " " -f1`
grep -B $count "// APP_CONSTANTS custom variable section starts here" $op_app_constants_hpp > 1.tmp
grep -A $count "// APP_CONSTANTS custom variable section ends here" $op_app_constants_hpp > 2.tmp
cat 1.tmp ac_app_constants.src qm_app_constants.src 2.tmp > $op_app_constants_hpp

count=`wc -l $op_app_constants_hpp | cut -d " " -f1`
grep -B $count "// APP_CONSTANTS custom ROI section starts here" $op_app_constants_hpp > 1.tmp
grep -A $count "// APP_CONSTANTS custom ROI section ends here" $op_app_constants_hpp > 2.tmp
cat 1.tmp roi.src 2.tmp > $op_app_constants_hpp

echo '#define APP_VERSION "'$app_version'"' > 3.tmp
count=`wc -l $op_app_constants_hpp | cut -d " " -f1`
grep -B $count "// APP_CONSTANTS Version definition starts here" $op_app_constants_hpp > 1.tmp
grep -A $count "// APP_CONSTANTS Version definition ends here" $op_app_constants_hpp > 2.tmp
cat 1.tmp 3.tmp 2.tmp > $op_app_constants_hpp

#creating app_variables.hpp file
count=`wc -l $op_app_variables_hpp | cut -d " " -f1`
grep -B $count "// APP_CONFIGS custom variable section starts here" $op_app_variables_hpp > 1.tmp
grep -A $count "// APP_CONFIGS custom variable section ends here" $op_app_variables_hpp > 2.tmp
cat 1.tmp ac_app_variables.src 2.tmp > $op_app_variables_hpp

count=`wc -l $op_app_variables_hpp | cut -d " " -f1`
grep -B $count "// QUICK_MENU custom variable section starts here" $op_app_variables_hpp > 1.tmp
grep -A $count "// QUICK_MENU custom variable section ends here" $op_app_variables_hpp > 2.tmp
cat 1.tmp qm_app_variables.src 2.tmp > $op_app_variables_hpp

#creating app_configs.hpp
count=`wc -l $op_app_configs_cpp | cut -d " " -f1`
grep -B $count "// PROCESS_APP_COMMANDS custom section starts here" $op_app_configs_cpp > 1.tmp
grep -A $count "// PROCESS_APP_COMMANDS custom section ends here" $op_app_configs_cpp > 2.tmp
cat 1.tmp ac_process_app_cmd.src qm_process_app_cmd.src 2.tmp > $op_app_configs_cpp

count=`wc -l $op_app_configs_cpp | cut -d " " -f1`
grep -B $count "// UPDATE_APP_VARIABLES custom section starts here" $op_app_configs_cpp > 1.tmp
grep -A $count "// UPDATE_APP_VARIABLES custom section ends here" $op_app_configs_cpp > 2.tmp
cat 1.tmp ac_update_app_variable.src qm_update_app_variable.src 2.tmp > $op_app_configs_cpp

count=`wc -l $op_app_configs_cpp | cut -d " " -f1`
grep -B $count "// RECORD_APP_VARIABLES custom section starts here" $op_app_configs_cpp > 1.tmp
grep -A $count "// RECORD_APP_VARIABLES custom section ends here" $op_app_configs_cpp > 2.tmp
cat 1.tmp ac_record_app_var.src qm_record_app_var.src 2.tmp > $op_app_configs_cpp

rm *.tmp
rm *.src

if [ "$error" -eq "0" ]; then
  echo ""
  echo "*************************************************"
  echo "*  Source files have been Successfully created  *"
  echo "*************************************************"
else
  echo ""
  echo "**************************************************" 1>&2
  echo "  Faced $error error(s) while parsing the XML file" 1>&2
  echo "**************************************************" 1>&2
fi
