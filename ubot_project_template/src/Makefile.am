######################################		SYSTEM SPECIFIC (DON'T MODIFY)		#######################################
bin_PROGRAMS = NUERA_APP
NUERA_APP_SOURCES = NUERA_APP.cpp application/application.cpp application_configurations/app_config.cpp camera_streamer/camera_streamer.cpp camera_streamer/sensor_i2c_wrapper.cpp image_processing/process_image.cpp io_nayanam/gpio_functions.cpp io_nayanam/i2c_wrapper.cpp io_nayanam/hsio.cpp serial_communication/serial.cpp system_configurations/sys_config.cpp system_configurations/set_network_config.cpp system_configurations/file_operations.cpp system_configurations/ini_reader.cpp system_configurations/ini.c tcp_communication/tcp_communication.cpp tcp_communication/tcp_server.cpp tcp_communication/tcp_client.cpp tcp_communication/tcp_stream.cpp utilities/utilities.cpp vpu_encoding/raw_conv.c vpu_encoding/ipu_conv.c vpu_encoding/vpu_jpeg.c xml_parser/xml_parser.cpp modbus/modbus.cpp 
AUTOMAKE_OPTIONS = subdir-objects
AM_CXXFLAGS = -O3 -DNUERA -I/opt/fslc-x11/2.2.4/sysroots/armv7at2hf-neon-fslc-linux-gnueabi/usr/include/libxml2 -I./user_include/ `pkg-config --cflags --libs opencv` -std=c++11 -w -Wno-write-strings
AM_LDFLAGS = -O3 -lxml2 -lm -lbayer2rgb3 -limxvpuapi -lpthread -L./user_lib/
#######################################################################################################################



######################################		USER DEFINED (CAN BE MODIFIED)		#######################################

# (TODO-USER) ADD the user defined .c or .cpp files (relative path from src folder)
NUERA_APP_SOURCES += optimised_image_processing/src/convertColor_simd.cpp optimised_image_processing/src/gaussianBlur3x3_simd.cpp optimised_image_processing/src/threshold_simd.cpp

# (TODO-USER) ADD required flags here
AM_CXXFLAGS += 
AM_LDFLAGS += -lcolor_coef -lSimd

#######################################################################################################################

CLEANFILES = *~
