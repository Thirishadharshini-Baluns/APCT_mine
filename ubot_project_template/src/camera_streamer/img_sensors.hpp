/**************************************************************************************************/
/*
 * @Company     : Soliton Technologies Pvt. Ltd.
 * @Project     : NUERA
 * @Module      : camera_streamer
 * @Author      : Viswakumaran Boopathi
 * @Class       : MT9V022, AR0134
 * @Description : These classes provides means to configure and control
 *                specific sensors by manipulating their registers
 */
/**************************************************************************************************/

#ifndef NUERA_CAMERA_STREAMER_IMG_SENSORS_HPP_
#define NUERA_CAMERA_STREAMER_IMG_SENSORS_HPP_

#include "sensor_interfaces.hpp"

#include <bitset>
#include <math.h>

#include "sensor_i2c_wrapper.hpp"
#include "system_configurations/globals.hpp"


namespace nuera {
  enum sensor_capture_mode {
    CONTINUOUS_MODE,
    SNAPSHOT_MODE,
  };

  // constants corresponds to MT9V024 sensor
  #define   MT9V024_I2C_SLAVE_ADDRESS   0x5C
  #define   MT9V024_I2C_BUFFER_LENGTH   3       // 3 bytes = 1 byte(8 bit) address + 2 bytes(16 bit) data
  #define   MT9V024_MAX_WIDTH           752
  #define   MT9V024_MAX_HEIGHT          480
  #define   MT9V024_MIN_EXPOSURE_TIME   0.03
  #define   MT9V024_MAX_EXPOSURE_TIME   1000
  #define   MT9V024_MIN_ANALOG_GAIN     1.0
  #define   MT9V024_MAX_ANALOG_GAIN     4.0
  #define   MT9V024_MIN_DIGITAL_GAIN    0.1
  #define   MT9V024_MAX_DIGITAL_GAIN    1.0

	class MT9V022: public ImageSensor {
    // member variables for storing sensor parameters
    bool    exposure_auto       = false;              // default mode --> false-manual exposure
    float   exposure_time       = 0.2;                // default exposure time (200µs)
    int     capture_mode        = CONTINUOUS_MODE;    // default mode --> 0-continuous capture
    int     image_left          = 0;
    int     image_top           = 0;
    int     image_width         = 752;
    int     image_height        = 480;
    int     horizontal_blanking = 0;
    bool    again_auto          = false;
    float   again_level         = 1.0;
    bool    dgain_auto          = false;
    float   dgain_gr_level      = 1.0;
    float   dgain_b_level       = 1.0;
    float   dgain_r_level       = 1.0;
    float   dgain_gb_level      = 1.0;

	public:
		MT9V022(int bus_no) {
			SPRINT("MT9V024-constructor");

			sen = new SensorI2C(bus_no, MT9V024_I2C_SLAVE_ADDRESS);
			sen->slave_init();
		}

		virtual void set_exposure_mode(bool _auto_mode) {
		  unsigned char buf[MT9V024_I2C_BUFFER_LENGTH];
		  buf[0] = 0xAF;
		  buf[1] = 0x00;

		  if(again_auto == true && _auto_mode == true) {
		    buf[2] = 0x03;
		  }
		  else if(again_auto == true && _auto_mode == false) {
		    buf[2] = 0x02;
		  }
		  else if(again_auto == false && _auto_mode == true) {
		    buf[2] = 0x01;
		  }
		  else {
		    buf[2] = 0x00;
		  }

      if(sen->write_data((const unsigned char *)buf, MT9V024_I2C_BUFFER_LENGTH))
        exposure_auto = _auto_mode;
		}

    virtual void set_exposure_time(float _time_in_ms) {
      int TRow;
      float tmp, clk_cycles;
      short coarse_shutter, fine_shutter;
      bool csw = false, fsw = false;

      _time_in_ms = _time_in_ms < MT9V024_MIN_EXPOSURE_TIME ? MT9V024_MIN_EXPOSURE_TIME : _time_in_ms;
      _time_in_ms = _time_in_ms > MT9V024_MAX_EXPOSURE_TIME ? MT9V024_MAX_EXPOSURE_TIME : _time_in_ms;

      clk_cycles = _time_in_ms * 25000000 / 1000;

      if(( image_width + horizontal_blanking ) < 690 ) {       // horizontal_blanking < 690
        TRow = 690;                                           // TRow = 690
      }
      else {
        TRow = image_width + horizontal_blanking;
      }

      if( clk_cycles >= (TRow + 0)) {
        coarse_shutter = clk_cycles / (TRow+0);
      }
      else {
        coarse_shutter = 0;
      }

      tmp = clk_cycles;
      while(tmp >= TRow) {
        tmp = tmp - TRow;
      }

      if((coarse_shutter == 0)&&(tmp<260)) {
        fine_shutter = 260;
      }
      else {
        fine_shutter = tmp;
      }

      unsigned char *temp;
      unsigned char buf[MT9V024_I2C_BUFFER_LENGTH] = {0};

      // calculating coarse shutter width
      temp = (unsigned char*)&coarse_shutter;
      buf[0] = 0x0B;
      buf[1] = temp[1];
      buf[2] = temp[0];
      if(sen->write_data((const unsigned char *)buf, MT9V024_I2C_BUFFER_LENGTH))
        csw = true;

      // calculating fine shutter width
      temp = (unsigned char*)&fine_shutter;
      buf[0] = 0xD5;
      buf[1] = temp[1];
      buf[2] = temp[0];

      // setting the integration time
      if(sen->write_data((const unsigned char *)buf, MT9V024_I2C_BUFFER_LENGTH))
        fsw = true;

      if(csw && fsw)
        exposure_time = _time_in_ms;
    }

    virtual void set_capture_mode(int _mode) {
      unsigned char buf[MT9V024_I2C_BUFFER_LENGTH] = {0};
      buf[0] = 0x07;

      if(_mode == SNAPSHOT_MODE) {
        buf[1] = 0x03;
        buf[2] = 0x98;
      }
      else if(_mode == CONTINUOUS_MODE) {
        buf[1] = 0x03;
        buf[2] = 0x88;
      }

      if(sen->write_data((const unsigned char *)buf, MT9V024_I2C_BUFFER_LENGTH))
        capture_mode = _mode;

      if(capture_mode == SNAPSHOT_MODE) {
        /* register setting to avoid noisy images @ trigger mode when
         * trigger frequency is too low frequency triggers
         */
        this->correct_sensor_bug();
      }

    }

    virtual void set_image_resolution(int _row_start, int _column_start, int _width, int _height)
    {
      unsigned char buf[MT9V024_I2C_BUFFER_LENGTH] = {0}, *temp;
      int HB = 0;
      bool l = false, t = false, w = false, h = false, hb = false, it = false;
      int left, top, width, height;

      left  = ( _row_start/8 ) * 8;
      top   = ( _column_start/8 ) * 8;
      width = ( _width/8 ) * 8;
      height = ( _height/8 ) * 8;

      image_width = width;                        // width and height will get configured through driver
      image_height = height;                      // no need for them to be configured here

      int horiz_blank;
      // refer Note: in page-15 of MT9V024 data sheet
      if(image_width < 627) {                     // if   (w < 627) | (w < 475)
        horiz_blank = 690 - image_width;          // HB =  690 - w  |  660 - w
      }
      else {
        horiz_blank = 61;                         // HB =     61    |    185
      }

      temp = (unsigned char*)&horiz_blank;
      buf[0] = 0x05;
      buf[1] = temp[1];
      buf[2] = temp[0];
      if(sen->write_data((const unsigned char *)buf, MT9V024_I2C_BUFFER_LENGTH))
        horizontal_blanking = horiz_blank;

      // correcting invalid user input
      if(left + width > MT9V024_MAX_WIDTH) {
        left = MT9V024_MAX_WIDTH - width;
      }
      if(top + height > MT9V024_MAX_HEIGHT) {
        top = MT9V024_MAX_HEIGHT - height;
      }

      left = left + 1;                            // to accommodate blank pixels
      temp = (unsigned char*)&left;
      buf[0] = 0x01;
      buf[1] = temp[1];
      buf[2] = temp[0];
      if(sen->write_data((const unsigned char *)buf, MT9V024_I2C_BUFFER_LENGTH))
        image_left = left - 1;

      top = top + 4;                              // to accommodate blank pixels
      temp = (unsigned char*)&top;
      buf[0] = 0x02;
      buf[1] = temp[1];
      buf[2] = temp[0];
      if(sen->write_data((const unsigned char *)buf, MT9V024_I2C_BUFFER_LENGTH))
        image_top = top - 4;

      // for mt9v024, if resolution is changed, then the integration time should also be changed accordingly
      set_exposure_time(exposure_time);

    }

    virtual void set_analog_gain_mode(bool _auto_mode) {
      unsigned char buf[MT9V024_I2C_BUFFER_LENGTH];
      buf[0] = 0xAF;
      buf[1] = 0x00;

      if(_auto_mode == true && exposure_auto == true) {
        buf[2] = 0x03;
      }
      else if(_auto_mode == true && exposure_auto == false) {
        buf[2] = 0x02;
      }
      else if(_auto_mode == false && exposure_auto == true) {
        buf[2] = 0x01;
      }
      else {
        buf[2] = 0x00;
      }

      if(sen->write_data((const unsigned char *)buf, MT9V024_I2C_BUFFER_LENGTH))
        again_auto = _auto_mode;
    }

    virtual void set_analog_gain(float _value) {
      unsigned char buf[MT9V024_I2C_BUFFER_LENGTH];
      buf[0] = 0x35;
      buf[1] = 0x00;

      _value = _value < MT9V024_MIN_ANALOG_GAIN ? MT9V024_MIN_ANALOG_GAIN : _value;
      _value = _value > MT9V024_MAX_ANALOG_GAIN ? MT9V024_MAX_ANALOG_GAIN : _value;

      // converting into hexadecimal equivalent
      // The analog gain range supported in the
      // MT9V024 is 1X – 4X with a step size of 6.25 percent
      int _again_level_hex = _value * 16;     // refer page 58 of MT9V024 Sensor data sheet

      buf[2] = _again_level_hex;

      if(sen->write_data((const unsigned char *)buf, MT9V024_I2C_BUFFER_LENGTH))
        again_level = _value;
    }

    virtual void set_digital_gain_mode(bool _auto_mode) {
      // MT9V024 doesn't have native digital gain control
      // so we added RGB channel adjustment using dgain_gr, _b & _r level values
      dgain_auto = _auto_mode;
    }

    virtual void set_digital_gain_green(float _value) {
    	// MT9V024 doesn't have digital gain control
      // instead is achieved by manipulating the individual channel values
      _value = _value < MT9V024_MIN_DIGITAL_GAIN ? MT9V024_MIN_DIGITAL_GAIN : _value;
      _value = _value > MT9V024_MAX_DIGITAL_GAIN ? MT9V024_MAX_DIGITAL_GAIN : _value;
      dgain_gr_level = _value;
    }

    virtual void set_digital_gain_blue(float _value) {
      // MT9V024 doesn't have digital gain control
      // instead is achieved by manipulating the individual channel values
      _value = _value < MT9V024_MIN_DIGITAL_GAIN ? MT9V024_MIN_DIGITAL_GAIN : _value;
      _value = _value > MT9V024_MAX_DIGITAL_GAIN ? MT9V024_MAX_DIGITAL_GAIN : _value;
      dgain_b_level = _value;
    }

    virtual void set_digital_gain_red(float _value) {
      // MT9V024 doesn't have digital gain control
      // instead is achieved by manipulating the individual channel values
      _value = _value < MT9V024_MIN_DIGITAL_GAIN ? MT9V024_MIN_DIGITAL_GAIN : _value;
      _value = _value > MT9V024_MAX_DIGITAL_GAIN ? MT9V024_MAX_DIGITAL_GAIN : _value;
      dgain_r_level = _value;
    }

    virtual void set_digital_gain_green2(float _value) {
      // MT9V024 doesn't have digital gain control
      // instead is achieved by manipulating the individual channel values
      _value = _value < MT9V024_MIN_DIGITAL_GAIN ? MT9V024_MIN_DIGITAL_GAIN : _value;
      _value = _value > MT9V024_MAX_DIGITAL_GAIN ? MT9V024_MAX_DIGITAL_GAIN : _value;
      dgain_gb_level = _value;
    }

    virtual bool get_exposure_mode(void) {
      return exposure_auto;
    }

    virtual float get_exposure_time(void) {
      return exposure_time;
    }

    virtual bool get_analog_gain_mode(void) {
      return again_auto;
    }

    virtual float get_analog_gain(void) {
      return again_level;
    }

    virtual int get_capture_mode(void) {
      return capture_mode;
    }

    virtual int get_image_row_start(void) {
      return image_left;
    }

    virtual int get_image_column_start(void) {
      return image_top;
    }

    virtual int get_image_width(void) {
      return image_width;
    }

    virtual int get_image_height(void) {
      return image_height;
    }

    virtual bool get_digital_gain_mode(void) {
      return dgain_auto;
    }

    virtual float get_digital_gain_green(void) {
      return dgain_gr_level;
    }

    virtual float get_digital_gain_blue(void) {
      return dgain_b_level;
    }

    virtual float get_digital_gain_red(void) {
      return dgain_r_level;
    }

    virtual float get_digital_gain_green2(void) {
      return dgain_gb_level;
    }

	private:
		SensorI2C *sen;

    void correct_sensor_bug(void) {
      /* Write 0xc503 value to 0x20 register for MT9V022/23 sensor to correct sensor bug.
       * If this register was not set here, the sensor would
       * give noisy images in trigger mode for low frequency triggers
       */
      unsigned char buf[MT9V024_I2C_BUFFER_LENGTH] = {0};

      std::cout << "updating 0X20 register" << std::endl;
      buf[0] = 0x20;
      buf[1] = 0x03;
      buf[2] = 0xC5;
      sen->write_data((const unsigned char *)buf, MT9V024_I2C_BUFFER_LENGTH);
    }
	};


	// constants corresponds to AR0134 sensor
	#define   AR0134_I2C_SLAVE_ADDRESS    0x10
	#define   AR0134_I2C_BUFFER_LENGTH    4       // 4 bytes = 2 byte(16 bit) address + 2 bytes(16 bit) data
	#define   AR0134_MAX_WIDTH            1280
	#define   AR0134_MAX_HEIGHT           960
	#define   AR0134_MIN_EXPOSURE_TIME    0.02
	#define   AR0134_MAX_EXPOSURE_TIME    1000
	#define   AR0134_MIN_ANALOG_GAIN      1.0
	#define   AR0134_MAX_ANALOG_GAIN      4.0
	#define   AR0134_MIN_DIGITAL_GAIN     0.1
	#define   AR0134_MAX_DIGITAL_GAIN     7.97
	#define   AR0134_YYYYY_STEP_SIZE      0.03125

  class AR0134: public ImageSensor
  {
    // member variables for storing sensor parameters
    bool    exposure_auto       = false;              // default mode --> false-manual exposure
    float   exposure_time       = 5;                  // default exposure time
    int     capture_mode        = CONTINUOUS_MODE;    // default mode --> 0-continuous capture
    int     image_left          = 0;
    int     image_top           = 0;
    int     image_width         = 1280;
    int     image_height        = 960;
    int     horizontal_blanking = 0;
    bool    again_auto          = false;
    float   again_level         = 1.0;
    bool		dgain_auto					= false;
    float		dgain_gr_level			= 20;
    float		dgain_b_level				= 20;
    float		dgain_r_level				= 20;
    float		dgain_gb_level			= 20;

  public:
    AR0134(int bus_no) {
      SPRINT("ARO134-constructor");

      sen = new SensorI2C(bus_no, AR0134_I2C_SLAVE_ADDRESS);
      sen->slave_init();
      default_setting();
    }

    virtual void set_exposure_mode(bool _mode) {
      /** Enabling Auto Exposure **/
			unsigned char query[2];
			unsigned char bitpos;
		  unsigned char buf[AR0134_I2C_BUFFER_LENGTH];
		  buf[0] = 0x31;
		  buf[1] = 0x00;
		  buf[2] = 0x00;
		  buf[3] = 0x00;

		  // Querying for current register value
			if(sen->write_data((const unsigned char *)buf, 2)) {
				sen->read_data((unsigned char *)query, 2);
			}
			bitpos = 0;					// register bit position to Auto Exposure
			if(_mode) {
				buf[3] = query[1] | (1u << bitpos);
			}
			else {
				buf[3] = query[1] & ~(1u << bitpos);
			}

			// updating the register value
      if(sen->write_data((const unsigned char *)buf, AR0134_I2C_BUFFER_LENGTH))
        exposure_auto = _mode;

      /* Enabling Embedded Stats and Data for On-Chip AE algorithm to work
       * Refer page 39 of AR0134 Developer Guide
       */
      buf[0] = 0x30;
      buf[1] = 0x64;
      buf[2] = 0x00;
      buf[3] = 0x00;

      // Querying for current register value
      if(sen->write_data((const unsigned char *)buf, 2)) {
        sen->read_data((unsigned char *)query, 2);
      }
      bitpos = 7;         // register bit position for Embedded Stats
      if(_mode) {
        buf[3] = query[1] | (1u << bitpos);
      }
      else {
        buf[3] = query[1] & ~(1u << bitpos);
      }

      bitpos = 0;         // register bit position for Embedded Data
      if(_mode) {
        buf[2] = query[0] | (1u << bitpos);
      }
      else {
        buf[2] = query[0] & ~(1u << bitpos);
      }

      // updating the register value
//      sen->write_data((const unsigned char *)buf, AR0134_I2C_BUFFER_LENGTH);
    }

    virtual void set_exposure_time(float _time_in_ms) {
      short coarse_shutter, fine_shutter;
      bool csw = false, fsw = false;

      _time_in_ms = _time_in_ms < AR0134_MIN_EXPOSURE_TIME ? AR0134_MIN_EXPOSURE_TIME : _time_in_ms;
      _time_in_ms = _time_in_ms > AR0134_MAX_EXPOSURE_TIME ? AR0134_MAX_EXPOSURE_TIME : _time_in_ms;

      coarse_shutter = _time_in_ms/0.018756;					// exp_time = coarse_int_time * TRow
      fine_shutter = 0;					// TRow = (active pixels + horizontal blanking pixels)/PIX CLK Freq
      													// TRow = 1388/74000000

      unsigned char *temp;
      unsigned char buf_1[AR0134_I2C_BUFFER_LENGTH] = {0};
      unsigned char buf_2[AR0134_I2C_BUFFER_LENGTH] = {0};

      temp = (unsigned char*)&coarse_shutter;
      buf_1[0] = 0x30;
      buf_1[1] = 0x12;
      buf_1[2] = temp[1];
      buf_1[3] = temp[0];
      if(sen->write_data((const unsigned char *)buf_1, AR0134_I2C_BUFFER_LENGTH))
        csw = true;

      temp = (unsigned char*)&fine_shutter;
      buf_2[0] = 0x30;
      buf_2[1] = 0x14;
      buf_2[2] = temp[1];
      buf_2[3] = temp[0];

      // setting the integration time
      if(sen->write_data((const unsigned char *)buf_2, AR0134_I2C_BUFFER_LENGTH))
        fsw = true;

      if(csw && fsw)
        exposure_time = _time_in_ms;
    }

    virtual void set_capture_mode(int _mode) {
    	unsigned char query[2];
      unsigned char buf[AR0134_I2C_BUFFER_LENGTH] = {0};
      buf[0] = 0x30;
      buf[1] = 0x1A;
      buf[2] = 0x00;
      buf[3] = 0x00;

      // Querying for current register value
			if(sen->write_data((const unsigned char *)buf, 2)) {
				sen->read_data((unsigned char *)query, 2);
			}

			unsigned char gpi_en = 0;					// register bit position to gpi_en (9th bit)
			unsigned char stream = 2;					// register bit position to stream (1st bit)

      if(_mode == SNAPSHOT_MODE) {
        buf[2] = query[0] | (1u << gpi_en);
        buf[3] = query[1] & ~(1u << stream);
      }
      else if(_mode == CONTINUOUS_MODE){
				buf[2] = query[0] & ~(1u << gpi_en);
				buf[3] = query[1] | (1u << stream);
			}

			// updating the register value
			if(sen->write_data((const unsigned char *)buf, AR0134_I2C_BUFFER_LENGTH))
			  capture_mode = _mode;
    }

    virtual void set_image_resolution(int _row_start, int _column_start, int _width, int _height) {
      bool l = false, t = false, hb = false, it = false;
      unsigned char buf[AR0134_I2C_BUFFER_LENGTH] = {0}, *temp;
      short tmp;

      int start_x, start_y, end_x, end_y;

      /* AR0134 doesn't have width and height register which leaves us with only one option
      to configure the end_x and end_y using width and height information */
      start_x = _row_start;
      start_y = _column_start;

      // correcting invalid user input
      if(start_x + _width > AR0134_MAX_WIDTH) {
        start_x = AR0134_MAX_WIDTH - _width;
      }
      if(start_y + _height > AR0134_MAX_HEIGHT) {
        start_y = AR0134_MAX_HEIGHT - _height;
      }

      end_x = start_x + _width - 1;
      end_y = start_y + _height - 1;

      tmp = start_x;
      temp = (unsigned char*)&tmp;
      buf[0] = 0x30;
      buf[1] = 0x04;
      buf[2] = temp[1];
      buf[3] = temp[0];
      if(sen->write_data((const unsigned char *)buf, AR0134_I2C_BUFFER_LENGTH))
        image_left = start_x;

      tmp = start_y;
      temp = (unsigned char*)&tmp;
      buf[0] = 0x30;
      buf[1] = 0x02;
      buf[2] = temp[1];
      buf[3] = temp[0];
      if(sen->write_data((const unsigned char *)buf, AR0134_I2C_BUFFER_LENGTH))
        image_top = start_y;

      tmp = end_x;
      temp = (unsigned char*)&tmp;
      buf[0] = 0x30;
      buf[1] = 0x08;
      buf[2] = temp[1];
      buf[3] = temp[0];
      if(sen->write_data((const unsigned char *)buf, AR0134_I2C_BUFFER_LENGTH))
        image_width= _width;

      tmp = end_y;
      temp = (unsigned char*)&tmp;
      buf[0] = 0x30;
      buf[1] = 0x06;
      buf[2] = temp[1];
      buf[3] = temp[0];
      if(sen->write_data((const unsigned char *)buf, AR0134_I2C_BUFFER_LENGTH))
        image_height = _height;
    }

    virtual void set_analog_gain_mode(bool _auto_mode) {
      // refer page no. 43 of AR0134 Developer Guide
			unsigned char query[2];
			unsigned char buf[AR0134_I2C_BUFFER_LENGTH];
			buf[0] = 0x31;
			buf[1] = 0x00;
			buf[2] = 0x00;
			buf[3] = 0x00;

			// Querying for current register value
			if(sen->write_data((const unsigned char *)buf, 2)) {
				sen->read_data((unsigned char *)query, 2);
			}

			unsigned char bitpos = 1;	// bit to set/reset to Enable/Disable Auto Analog Gain (refer page-20 of AR0134_RR_C.pdf)
			if(_auto_mode) {
				buf[3] = query[1] | (1u << bitpos);
			}
			else {
				buf[3] = query[1] & ~(1u << bitpos);
			}

			// updating the register value
			if(sen->write_data((const unsigned char *)buf, AR0134_I2C_BUFFER_LENGTH))
				again_auto = _auto_mode;
    }

    virtual void set_analog_gain(float _value) {
    	unsigned char query[2];
    	unsigned char buf[AR0134_I2C_BUFFER_LENGTH] = {0}, *temp;
      buf[0] = 0x30;
      buf[1] = 0xB0;
      buf[2] = 0x00;
      buf[3] = 0x00;

      _value = _value < AR0134_MIN_ANALOG_GAIN ? AR0134_MIN_ANALOG_GAIN : _value;
      _value = _value > AR0134_MAX_ANALOG_GAIN ? AR0134_MAX_ANALOG_GAIN : _value;

      _value = roundf(_value);

      short tmp = _value - 1;   // value 00 -> 1x, 01 -> 2x, 10 -> 4x, 11 -> 8x (refer AR0134_RR_C.pdf)

      temp = (unsigned char*)&tmp;

      // Querying for current register value
      if(sen->write_data((const unsigned char *)buf, 2)) {
        sen->read_data((unsigned char *)query, 2);
      }

      unsigned char bitpos = 4; // bit to set/reset to Enable/Disable Auto Analog Gain (refer page-20 of AR0134_RR_C.pdf)
      query[1] = query[1] & ~(3u << bitpos);      // resetting 4th and 5th bits
      buf[3] = query[1] | (temp[0] << bitpos);    // setting the values

      if(sen->write_data((const unsigned char *)buf, AR0134_I2C_BUFFER_LENGTH))
				again_level = _value;
    }

    virtual void set_digital_gain_mode(bool _auto_mode) {
      // refer page no. 43 of AR0134 Developer Guide
			unsigned char query[2];
			unsigned char buf[AR0134_I2C_BUFFER_LENGTH];
			buf[0] = 0x31;
			buf[1] = 0x00;
			buf[2] = 0x00;
			buf[3] = 0x00;

			// Querying for current register value
			if(sen->write_data((const unsigned char *)buf, 2)) {
				sen->read_data((unsigned char *)query, 2);
			}
			unsigned char bitpos = 4;					// register bit position to Auto Analog Gain
			if(_auto_mode) {
				buf[3] = query[1] | (1u << bitpos);
			}
			else {
				buf[3] = query[1] & ~(1u << bitpos);
			}

			// updating the register value
			if(sen->write_data((const unsigned char *)buf, AR0134_I2C_BUFFER_LENGTH))
				dgain_auto = _auto_mode;
    }

    virtual void set_digital_gain_green(float _value) {
    	unsigned char buf[AR0134_I2C_BUFFER_LENGTH] = {0}, *temp, bitpos = 4;
      buf[0] = 0x30;
      buf[1] = 0x56;
      buf[2] = 0x00;
      buf[3] = 0x00;

      _value = _value < AR0134_MIN_DIGITAL_GAIN ? AR0134_MIN_DIGITAL_GAIN : _value;
      _value = _value > AR0134_MAX_DIGITAL_GAIN ? AR0134_MAX_DIGITAL_GAIN : _value;

    	int xxx = floorf(_value);
    	int yyyyy = (_value - xxx)/AR0134_YYYYY_STEP_SIZE;    // refer page 49 of AR0134_DG__C.pdf

      short tmp_xxx = xxx;
    	temp = (unsigned char*)&tmp_xxx;
      buf[3] = buf[3] | (temp[0] << bitpos);

      short tmp_yyyyy = yyyyy;
      temp = (unsigned char*)&tmp_yyyyy;
      buf[3] = buf[3] | (temp[0] << 0 );

      if(sen->write_data((const unsigned char *)buf, AR0134_I2C_BUFFER_LENGTH))
        dgain_gr_level = tmp_xxx + (tmp_yyyyy*AR0134_YYYYY_STEP_SIZE);
    }

    virtual void set_digital_gain_blue(float _value) {
      unsigned char buf[AR0134_I2C_BUFFER_LENGTH] = {0}, *temp, bitpos = 4;
    	buf[0] = 0x30;
      buf[1] = 0x58;
      buf[2] = 0x00;
      buf[3] = 0x00;

      _value = _value < AR0134_MIN_DIGITAL_GAIN ? AR0134_MIN_DIGITAL_GAIN : _value;
      _value = _value > AR0134_MAX_DIGITAL_GAIN ? AR0134_MAX_DIGITAL_GAIN : _value;

      int xxx = floorf(_value);
      int yyyyy = (_value - xxx)/AR0134_YYYYY_STEP_SIZE;

      short tmp_xxx = xxx;
      temp = (unsigned char*)&tmp_xxx;
      buf[3] = buf[3] | (temp[0] << bitpos);

      short tmp_yyyyy = yyyyy;
      temp = (unsigned char*)&tmp_yyyyy;
      buf[3] = buf[3] | (temp[0] << 0 );

      if(sen->write_data((const unsigned char *)buf, AR0134_I2C_BUFFER_LENGTH))
       dgain_b_level = tmp_xxx + (tmp_yyyyy*AR0134_YYYYY_STEP_SIZE);
    }

    virtual void set_digital_gain_red(float _value) {
      unsigned char buf[AR0134_I2C_BUFFER_LENGTH] = {0}, *temp, bitpos = 4;
    	buf[0] = 0x30;
      buf[1] = 0x5A;
      buf[2] = 0x00;
      buf[3] = 0x00;

      _value = _value < AR0134_MIN_DIGITAL_GAIN ? AR0134_MIN_DIGITAL_GAIN : _value;
      _value = _value > AR0134_MAX_DIGITAL_GAIN ? AR0134_MAX_DIGITAL_GAIN : _value;

      int xxx = floorf(_value);
      int yyyyy = (_value - xxx)/AR0134_YYYYY_STEP_SIZE;

      short tmp_xxx = xxx;
      temp = (unsigned char*)&tmp_xxx;
      buf[3] = buf[3] | (temp[0] << bitpos);

      short tmp_yyyyy = yyyyy;
      temp = (unsigned char*)&tmp_yyyyy;
      buf[3] = buf[3] | (temp[0] << 0 );

      if(sen->write_data((const unsigned char *)buf, AR0134_I2C_BUFFER_LENGTH))
       dgain_r_level = tmp_xxx + (tmp_yyyyy*AR0134_YYYYY_STEP_SIZE);
    }

    virtual void set_digital_gain_green2(float _value) {
      unsigned char buf[AR0134_I2C_BUFFER_LENGTH] = {0}, *temp, bitpos = 4;
    	buf[0] = 0x30;
      buf[1] = 0x5C;
      buf[2] = 0x00;
      buf[3] = 0x00;

      _value = _value < AR0134_MIN_DIGITAL_GAIN ? AR0134_MIN_DIGITAL_GAIN : _value;
      _value = _value > AR0134_MAX_DIGITAL_GAIN ? AR0134_MAX_DIGITAL_GAIN : _value;

      int xxx = floorf(_value);
      int yyyyy = (_value - xxx)/AR0134_YYYYY_STEP_SIZE;

      short tmp_xxx = xxx;
      temp = (unsigned char*)&tmp_xxx;
      buf[3] = buf[3] | (temp[0] << bitpos);

      short tmp_yyyyy = yyyyy;
      temp = (unsigned char*)&tmp_yyyyy;
      buf[3] = buf[3] | (temp[0] << 0 );

      if(sen->write_data((const unsigned char *)buf, AR0134_I2C_BUFFER_LENGTH))
       dgain_gb_level = tmp_xxx + (tmp_yyyyy*AR0134_YYYYY_STEP_SIZE);
    }

    virtual bool get_exposure_mode(void) {
      return exposure_auto;
    }

    virtual float get_exposure_time(void) {
      return exposure_time;
    }

    virtual bool get_analog_gain_mode(void) {
      return again_auto;
    }

    virtual float get_analog_gain(void) {
      return again_level;
    }

    virtual int get_image_row_start(void) {
      return image_left;
    }

    virtual int get_image_column_start(void) {
      return image_top;
    }

    virtual int get_image_width(void) {
      return image_width;
    }

    virtual int get_image_height(void) {
      return image_height;
    }

    virtual bool get_digital_gain_mode(void) {
      return dgain_auto;
    }

    virtual float get_digital_gain_green(void) {
      return dgain_gr_level;
    }

    virtual float get_digital_gain_blue(void) {
      return dgain_b_level;
    }

    virtual float get_digital_gain_red(void) {
      return dgain_r_level;
    }

    virtual float get_digital_gain_green2(void) {
      return dgain_gb_level;
    }

    virtual int get_capture_mode(void) {
      return capture_mode;
    }

  private:
    SensorI2C *sen;

    void default_setting(void) {
      unsigned char buf[AR0134_I2C_BUFFER_LENGTH] = {0};

      // register setting to remove embedded data
      buf[0] = 0x30;
      buf[1] = 0x64;
      buf[2] = 0x18;
      buf[3] = 0x02;
      sen->write_data((const unsigned char *)buf, AR0134_I2C_BUFFER_LENGTH);

      // register setting to avoid double frame valid
      buf[0] = 0x30;
      buf[1] = 0x0C;
      buf[2] = 0x06;
      buf[3] = 0x72;
      sen->write_data((const unsigned char *)buf, AR0134_I2C_BUFFER_LENGTH);
    }
  };
}

#endif // NUERA_CAMERA_STREAMER_IMG_SENSORS_HPP_
