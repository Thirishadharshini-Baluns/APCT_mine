/**************************************************************************************************/
/*
 * @Company     : Baluns Technologies
 */
/**************************************************************************************************/

#ifndef NUERA_IO_NAYANAM_I2C_WRAPPER_HPP_
#define NUERA_IO_NAYANAM_I2C_WRAPPER_HPP_


signed int Slave_Init(unsigned char i2c_busnumber, unsigned char slave_address,unsigned int force_access);

signed char Set_GPO_State(unsigned char GPO_number, unsigned char State);
signed char Toggle_GPO_State(unsigned char GPO_number, unsigned int toggle_time_ms);

signed char Set_LED_State(unsigned char LED_number, unsigned char State);
signed char Toggle_LED_State(unsigned char LED_number, unsigned int toggle_time_ms);

signed char Get_GPO_State(unsigned char GPO_number, unsigned char* State);
signed char Get_GPI_State(unsigned char GPI_number, unsigned char* State);

signed char Set_Strobe_Mode(unsigned char Strobe_number, unsigned char mode);
signed char Set_Strobe_Time(unsigned char Strobe_number, unsigned int strobe_time_us);
signed char Get_Strobe_Time(unsigned char Strobe_number, unsigned int* strobe_time_us);

signed char Focus_Control(unsigned char direction, unsigned int clk_count);
signed char Zoom_Control(unsigned char direction, unsigned int clk_count);

/*****************************************************/
signed char Set_Timer_Clock(unsigned int clk_count);        // Don't use these function calls as it would
signed char Get_Timer_Clock(unsigned int* clk_count);       // break the existing system resulting unexpected behavior
/*****************************************************/

signed char Get_FW_Version(unsigned char *version);


signed char Debug_Print(unsigned char Enable);
void GetErrorDescription(signed char ErrorCode, char ErrorDescription[]);
void GetVersion(unsigned int *version_number);

void Close_IO(void);


#endif // NUERA_IO_NAYANAM_I2C_WRAPPER_HPP_
