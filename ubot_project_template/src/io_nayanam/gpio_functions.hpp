/**************************************************************************************************/
/*
 * @Company     : Baluns Technologies
 */
/**************************************************************************************************/

#ifndef NUERA_IO_NAYANAM_GPIO_FUNCTIONS_HPP_
#define NUERA_IO_NAYANAM_GPIO_FUNCTIONS_HPP_

#include <string>

/**
 * @brief   Initializes the I2C Slave device
 *
 * @return  int, Returns 0 on success or -1 on error
 */
int Init_IO_Peripheral(std::string *version);

/**
 * @brief   Initializes the Hardware Trigger Mechanism of the device
 *
 * @return  int, Returns 0 on success or -1 on error
 */
int Init_Trigger(void (*callback_function) (int), bool trigger_mode);

/**
 * @brief   Starts Monitoring for Hardware Trigger in the configured Pin
 *
 * @return  int, Returns 0 on success or -1 on error
 */
void Start_Trigger_Monitor();

/**
 * @brief   Stops Monitoring for Hardware Trigger in the configured Pin
 *
 * @return  int, Returns 0 on success or -1 on error
 */
void Stop_Trigger_Monitor();

/**
 * @brief   Checks whether the GPI 1 state is Active High
 *
 * @return  int, Returns 1 if GPI 1 is High or 0 if low or -1 on error
 */
int Check_GPI_1_Active_State(unsigned char state);

/**
 * @brief   Checks whether the GPI 2 state is Active High
 *
 * @return  int, Returns 1 if GPI 2 is High or 0 if low or -1 on error
 */
int Check_GPI_2_Active_State(unsigned char state);

/**
 * @brief   Sets GPO 1 state to High
 *
 * @return  int, Returns 0 on Success or -1 on Error
 */
int Set_GPO_1_HIGH();

/**
 * @brief   Sets GPI 1 state to Low
 *
 * @return  int, Returns 0 on Success or -1 on Error
 */
int Set_GPO_1_LOW();

/**
 * @brief   Toggles GPI O state for the specified time (in ms)
 *
 * @return  int, Returns 0 on Success or -1 on Error
 */
int Toggle_GPO_1(unsigned int time_ms);

/**
 * @brief   Checks whether the GPO 1 state is Active High
 *
 * @return  int, Returns 1 if GPI 1 is High or 0 if Low or -1 on error
 */
int Check_GPO_1_Active_State(unsigned char state);

/**
 * @brief   Sets GPO 2 state to High
 *
 * @return  int, Returns 0 on Success or -1 on Error
 */
int Set_GPO_2_HIGH();

/**
 * @brief   Sets GPO 2 state to Low
 *
 * @return  int, Returns 0 on Success or -1 on Error
 */
int Set_GPO_2_LOW();

/**
 * @brief   Toggles GPO 2 state for the specified time (in ms)
 *
 * @return  int, Returns 0 on Success or -1 on Error
 */
int Toggle_GPO_2(unsigned int time_ms);

/**
 * @brief   Checks whether the GPO 2 state is Active High
 *
 * @return  int, Returns 1 if GPO 1 is High or 0 if Low or -1 on error
 */
int Check_GPO_2_Active_State(unsigned char state);

/**
 * @brief   Sets LED 1 to ON state
 *
 * @return  int, Returns 0 on Success or -1 on error
 */
int Set_SYS_R_LED_ON();

/**
 * @brief   Sets LED 1 to OFF state
 *
 * @return  int, Returns 0 on Success or -1 on error
 */
int Set_SYS_R_LED_OFF();

/**
 * @brief   Toggles LED 1 state for specified time (in ms)
 *
 * @return  int, Returns 0 on Success or -1 on error
 */
int Toggle_SYS_R_LED(unsigned int time_ms);

/**
 * @brief   Sets LED 2 to ON state
 *
 * @return  int, Returns 0 on Success or -1 on error
 */
int Set_SYS_G_LED_ON();

/**
 * @brief   Sets LED 2 to OFF state
 *
 * @return  int, Returns 0 on Success or -1 on error
 */
int Set_SYS_G_LED_OFF();

/**
 * @brief   Toggles LED 2 state for specified time (in ms)
 *
 * @return  int, Returns 0 on Success or -1 on error
 */
int Toggle_SYS_G_LED(unsigned int time_ms);

/**
 * @brief   Sets LED 3 to ON state
 *
 * @return  int, Returns 0 on Success or -1 on error
 */
int Set_USR_R_LED_ON();

/**
 * @brief   Sets LED 3 to OFF state
 *
 * @return  int, Returns 0 on Success or -1 on error
 */
int Set_USR_R_LED_OFF();

/**
 * @brief   Toggles LED 3 state for specified time (in ms)
 *
 * @return  int, Returns 0 on Success or -1 on error
 */
int Toggle_USR_R_LED(unsigned int time_ms);

/**
 * @brief   Sets LED 4 to ON state.
 *
 * @return  int, Returns 0 on Success or -1 on error.
 */
int Set_USR_G_LED_ON();

/**
 * @brief   Sets LED 4 to OFF state
 *
 * @return  int, Returns 0 on Success or -1 on error
 */
int Set_USR_G_LED_OFF();

/**
 * @brief   Toggles LED 4 state for specified time (in ms)
 *
 * @return  int, Returns 0 on Success or -1 on error
 */
int Toggle_USR_G_LED(unsigned int time_ms);

/**
 * @brief   Sets the Strobe 1 Mode to External
 *
 * @return  int, Returns 0 on Success or -1 on error
 */
int Set_Strobe_1_Mode_EXTERNAL();

/**
 * @brief   Sets the Strobe 1 Mode to Manual
 *
 * @return  int, Returns 0 on Success or -1 on error
 */
int Set_Strobe_1_Mode_MANUAL();

/**
 * @brief   Sets Strobe 1 Off
 *
 * @return  int, Returns 0 on Success or -1 on error
 */
int Set_Strobe_1_OFF();

/**
 * @brief   Sets the Strobe 1 Manual Mode Timing (in us)
 *
 * @return  int, Returns 0 on Success or -1 on error
 */
int Set_Strobe_1_Manual_TIME(unsigned int time_us);

/**
 * @brief   Returns Strobe 1 Manual Mode Timing value(in us)
 *
 * @return  unsigned int, Returns the Time value on Success or 0 on error
 */
unsigned int Get_Strobe_1_Manual_TIME();

/**
 * @brief   Sets the Strobe 2 Mode to External
 *
 * @return  int, Returns 0 on Success or -1 on error
 */
int Set_Strobe_2_Mode_EXTERNAL();

/**
 * @brief   Sets the Strobe 2 Mode to Manual
 *
 * @return  int, Returns 0 on Success or -1 on error
 */
int Set_Strobe_2_Mode_MANUAL();

/**
 * @brief   Sets Strobe 2 Off
 *
 * @return  int, Returns 0 on Success or -1 on error
 */
int Set_Strobe_2_OFF();

/**
 * @brief   Sets the Strobe 2 Manual Mode Timing (in us)
 *
 * @return  int, Returns 0 on Success or -1 on error
 */
int Set_Strobe_2_Manual_TIME(unsigned int time_us);

/**
 * @brief   Returns Strobe 2 Manual Mode Timing value(in us)
 *
 * @return  unsigned int, Returns the Time value on Success or 0 on error
 */
unsigned int Get_Strobe_2_Manual_TIME();

/* Below functions are meant only for experimental purpose and not for usage */
int focus_frwd(unsigned int steps);
int focus_rvrs(unsigned int steps);
int zoom_frwd(unsigned int steps);
int zoom_rvrs(unsigned int steps);

/**
 * @brief   Shutsdown HSIO operations
 */
void exit_hsio();

/**
 * @brief   Shutsdown GPIO operations
 */
void Shut_Down_Gpio();


#endif // NUERA_IO_NAYANAM_GPIO_FUNCTIONS_HPP_
