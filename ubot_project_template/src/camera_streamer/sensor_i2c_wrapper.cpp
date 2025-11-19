/**************************************************************************************************/
/*
 * @Company     : Soliton Technologies Pvt. Ltd.
 * @Project     : NUERA
 * @Module      : camera_streamer
 * @Author      : Viswakumaran Boopathi
 * @Class       : SensorI2C
 * @Description : This Class provides means to manage the sensor related
 *                I2C read/write operations
 */
/**************************************************************************************************/

#include "camera_streamer/sensor_i2c_wrapper.hpp"

#include <linux/i2c-dev.h>

#include <sys/ioctl.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

using namespace nuera;

SensorI2C::SensorI2C(int bus_number, int slave_id)
{
  is_force_access = true;
  bus_id 					= bus_number;
  slave_address 	= slave_id;
}

int SensorI2C::slave_init()
{
  sprintf(filename, "/dev/i2c-%d", bus_id);

  if((file_id = open(filename, O_RDWR | O_NONBLOCK)) < 0)
    return -1;

  if(is_force_access)
  {
    if(ioctl(file_id, I2C_SLAVE_FORCE, slave_address) < 0)
      return -1;
  }
  else
  {
    if(ioctl(file_id, I2C_SLAVE, slave_address) < 0)
      return -1;
  }
  return 0;
}

bool SensorI2C::write_data(const unsigned char *buffer, unsigned int buf_size)
{
  if(write(file_id, buffer, buf_size) != buf_size)
    return false;
  return true;
}

bool SensorI2C::read_data(unsigned char *buffer, unsigned int buf_size)
{
  if(read(file_id, buffer, buf_size) != buf_size)
    return false;
  return true;
}

SensorI2C::~SensorI2C()
{
	close(file_id);
}
