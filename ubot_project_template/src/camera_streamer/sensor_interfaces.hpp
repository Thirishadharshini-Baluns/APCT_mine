/**************************************************************************************************/
/*
 * @Company     : Soliton Technologies Pvt. Ltd.
 * @Project     : NUERA
 * @Module      : camera_streamer
 * @Author      : Viswakumaran Boopathi
 * @Class       : SensorSettings
 * @Description : A virtual class to implement necessary methods to configure
 *                and control sensor operations
 */
/**************************************************************************************************/

#ifndef NUERA_CAMERA_STREAMER_SENSOR_INTERFACES_HPP_
#define NUERA_CAMERA_STREAMER_SENSOR_INTERFACES_HPP_

namespace nuera {

  /**
   * @brief   A class containing the basic methods for configuring the sensor settings
   */
	class SensorSettings
	{
	public:
	  /**
	   * @brief Destructor
	   */
		virtual ~SensorSettings(){}

    /**
     * @brief   Sets the Capture mode for the sensor
     *
     * @param   _mode, an integer which determines the capture mode of the sensor
     */
    virtual void set_capture_mode(int _mode)                            = 0;

    /**
     * @brief   Sets the Image Resolution for the sensor
     *
     * @param   _row_start, an int value to set the row start pixel position of the Sensor
     * @param   _column_start, an int value to set the column start pixel position of the Sensor
     * @param   _width, an int value to set the width of the Sensor
     * @param   _height, an int value to set the height of the Sensor
     */
    virtual void set_image_resolution(int _row_start, int _column_start,
                                      int _width, int _height)          = 0;

		/**
		 * @brief   Sets the Exposure mode of the sensor
		 *
		 * @param   _auto_mode, a boolean True to set Auto Exposure
		 */
		virtual void set_exposure_mode(bool _auto_mode)                     = 0;

    /**
     * @brief   Sets the Exposure time of the sensor
     *
     * @param   _time_in_ms, a float value to set the Exposure time in milliseconds
     */
    virtual void set_exposure_time(float _time_in_ms)                   = 0;

    /**
     * @brief   Sets the Analog Gain mode either to Automatic or Manual control
     *
     * @param   _auto_mode, a boolean which should be True to enable Auto Analog gain
     *                                            and False to disable it
     */
    virtual void set_analog_gain_mode(bool _auto_mode)                  = 0;

    /**
     * @brief   Sets the Analog Gain mode
     *
     * @param   _value, a float value which determines the Analog gain
     */
    virtual void set_analog_gain(float _value)                          = 0;

    /**
     * @brief   Sets the Digital Gain mode (either Automatic or Manual)
     *
     * @param   _auto_mode, a boolean which should be True to enable Auto Digital gain
     *                                            and False to disable it
     */
    virtual void set_digital_gain_mode(bool _auto_mode)                 = 0;

    /**
     * @brief   Sets the Digital Gain Green value
     *
     * @param   _value, a float value which determines the Digital Green gain
     */
    virtual void set_digital_gain_green(float _value)                   = 0;

    /**
     * @brief   Sets the Digital Gain Blue value
     *
     * @param   _value, a float value which determines the Digital Blue gain
     */
    virtual void set_digital_gain_blue(float _value)                    = 0;

    /**
     * @brief   Sets the Digital Gain Red value
     *
     * @param   _value, a float value which determines the Digital Red gain
     */
    virtual void set_digital_gain_red(float _value)                     = 0;

    /**
     * @brief   Sets the Digital Gain Green2 value
     *
     * @param   _value, a float value which determines the Digital Green2 gain
     */
    virtual void set_digital_gain_green2(float _value)                  = 0;

    /**
     * @brief   Queries for the current Capture mode from the sensor
     *
     * @return  boolean, True if sensor is in Trigger/Snapshot mode or False if in Continuous mode
     */
    virtual int get_capture_mode(void)                                  = 0;

    /**
     * @brief   Queries for the current Image Row start pixel from the sensor
     *
     * @return  int, current image row start value(in pixel) configured in the sensor
     */
    virtual int get_image_row_start(void)                               = 0;

    /**
     * @brief   Queries for the current Image Column start pixel from the sensor
     *
     * @return  int, current image column start value(in pixel) configured in the sensor
     */
    virtual int get_image_column_start(void)                            = 0;

    /**
     * @brief   Queries for the current Image Width from the sensor
     *
     * @return  int, current image width value(in pixel) configured in the sensor
     */
    virtual int get_image_width(void)                                   = 0;

    /**
     * @brief   Queries for the current Image Height from the sensor
     *
     * @return  int, current image height value(in pixel) configured in the sensor
     */
    virtual int get_image_height(void)                                  = 0;

    /**
     * @brief   Queries for the current Exposure mode from the sensor
     *
     * @return  boolean, True if sensor is in Auto Exposure mode or False if in Manual mode
     */
    virtual bool get_exposure_mode(void)                                = 0;

    /**
     * @brief   Queries for the current Exposure time from the sensor
     *
     * @return  float, current exposure time(in milliseconds) configured in the sensor
     */
    virtual float get_exposure_time(void)                               = 0;

    /**
     * @brief   Queries for the current Analog gain mode from the sensor
     *
     * @return  boolean, True if sensor is in Auto Analog gain mode or False if in Manual mode
     */
    virtual bool get_analog_gain_mode(void)                             = 0;

    /**
     * @brief   Queries for the current Analog gain from the sensor
     *
     * @return  float, current Analog gain configured in the sensor
     */
    virtual float get_analog_gain(void)                                 = 0;

    /**
     * @brief   Queries for the current Digital gain mode from the sensor
     *
     * @return  boolean, True if sensor is in Auto Digital gain mode or False if in Manual mode
     */
    virtual bool get_digital_gain_mode(void)                            = 0;

    /**
     * @brief   Queries for the current Digital gain green level from the sensor
     *
     * @return  float, current Digital gain green level configured in the sensor
     */
    virtual float get_digital_gain_green(void)                          = 0;

    /**
     * @brief   Queries for the current Digital gain blue level from the sensor
     *
     * @return  float, current Digital gain blue level configured in the sensor
     */
    virtual float get_digital_gain_blue(void)                           = 0;

    /**
     * @brief   Queries for the current Digital gain red level from the sensor
     *
     * @return  float, current Digital gain red level configured in the sensor
     */
    virtual float get_digital_gain_red(void)                            = 0;

    /**
     * @brief   Queries for the current Digital gain green2 level from the sensor
     *
     * @return  float, current Digital gain green2 level configured in the sensor
     */
    virtual float get_digital_gain_green2(void)                         = 0;
	};

	class ImageSensor:public SensorSettings
	{
	public:
		ImageSensor()
	  {}
		~ImageSensor()
		{}
	};

}
#endif // NUERA_CAMERA_STREAMER_SENSOR_INTERFACES_HPP_
