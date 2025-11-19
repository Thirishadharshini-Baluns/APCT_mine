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

#ifndef NUERA_CAMERA_STREAMER_SENSOR_I2C_WRAPPER_HPP_
#define NUERA_CAMERA_STREAMER_SENSOR_I2C_WRAPPER_HPP_

namespace nuera {

  class SensorI2C
  {
   public:
     int bus_id;
     int slave_address;
     bool is_force_access;

     int slave_init();

     bool read_data(unsigned char *buffer, unsigned int buf_size);

     bool write_data(const unsigned char *buffer, unsigned int buf_size);

     SensorI2C(int bus_number, int slave_id);

     ~SensorI2C();

  private:
     char filename[100];
     int file_id = -1;
  };

}
#endif // NUERA_CAMERA_STREAMER_SENSOR_I2C_WRAPPER_HPP_
