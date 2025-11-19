/**************************************************************************************************/
/*
 * @Company     : Baluns Technologies
 */
/**************************************************************************************************/

#include "i2c_wrapper.hpp"

#include <linux/i2c-dev.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>
#include <memory>
#include <string>
#include <array>

#include "command_list.hpp"
#include "io_constants.hpp"
#include "wrapper_errors.hpp"

//Read response from MSP430 instead of return SUCCESS;

using namespace std;

int file;
unsigned char g_PrintEnable = FALSE;

string exec(const char* cmd)
{
  array<char, 128> buffer;
  string result;
  shared_ptr<FILE> pipe(popen(cmd, "r"), pclose);
  if (!pipe) throw std::runtime_error("popen() failed!");
  while (!feof(pipe.get()))
  {
    if (fgets(buffer.data(), 128, pipe.get()) != NULL)
      result += buffer.data();
  }
  return result;
}

signed int Slave_Init(unsigned char i2c_busnumber, unsigned char slave_address,unsigned int force_access)
{
  unsigned char data;
  char filename[30] ;
  unsigned char buf[255];

	sprintf(filename,"/dev/i2c-%d",i2c_busnumber);
	if(TRUE == g_PrintEnable)
	{
		printf("\nSlave_Init fn");
		printf("\nfilename:%s",filename);
	}
	if ((file = open(filename, O_RDWR)) < 0)
	{
		if(TRUE == g_PrintEnable)
			printf("\nI2C file opening failed:");
		return I2C_FILE_OPEN_FAILED; //error code for i2c bus open fail
	}
	//if doesnt open, we can try /dev/i2c2 or /dev/i2c/2

	if(force_access == TRUE)
	{
		if (ioctl(file, I2C_SLAVE_FORCE , slave_address) < 0)
		{
			if(TRUE == g_PrintEnable)
				printf("\nI2C file opening failed(for slave addr with force)");
			return I2C_DEVICE_NOT_FOUND; //error code for Failed to talk to slave
		}
	}
	else
	{
		if (ioctl(file, I2C_SLAVE , slave_address) < 0)
		{
			if(TRUE == g_PrintEnable)
				printf("\nI2C file opening failed(for slave addr without force)");
			return I2C_FILE_OPEN_FAILED; //error code for Failed to acquire bus access and/or talk to slave
		}
	}

	return SUCCESS;
}

signed char read_response(int file,unsigned char cmd_id,unsigned char buf[])
{
	unsigned char read_len;
	signed char ret,status;
		
	//Read response length from MSP430
	ret = read(file, &read_len, 1 );
	if(ret !=1)
	{
	  	return I2C_READ_LEN_FAILED; //error code
	}
	if(TRUE == g_PrintEnable)
		printf("\nread_len:0x%x",read_len);

	//Read status from MSP430
	ret = read(file, &status, 1 );
	if(ret !=1)
	{
	  return I2C_READ_STATUS_FAILED; //error code
	}
	if(TRUE == g_PrintEnable)
		printf("\nstatus:%d,cmd:%d\n", status, cmd_id); 
	if(status != cmd_id)
	{
		if((read_len-1) > 0)
		{
			read(file, NULL,(read_len-1) ); //Dummy read to avoid mismatch in following functions
		}	
		return status;
	}
	//Read response data from MSP430
	if((read_len-1) > 0)
	{
		ret = read(file, buf,(read_len-1) );
		if( ret != (read_len-1) )
		{
		  	return I2C_READ_DATA_FAILED; //error code
		}	
	}
	return SUCCESS;
}
	
signed char Set_GPO_State(unsigned char GPO_number, unsigned char State)
{
	unsigned char index=1;
	unsigned char buf[64];
	unsigned char read_len;
	signed char ret;

	buf[index++] = SET_OUTPUT; //CMD_ID
	buf[index++] = GPO_number; //GPO_NUMBER
	if(HIGH == State)
	{
		buf[index++] = 0xFF;
		buf[index++] = 0xFF;  //Set 0xFFFF for time
	}
	else
	{
		buf[index++] = 0x00;
		buf[index++] = 0x00;  //Set 0x0000 for time
	}

	buf[index] = 0xFF; //EOF

	buf[0] = index; //Length of the packet

	if(index > MAX_PACKET_SIZE)
	{
		return MAX_BUF_SIZE_EXCEED; //error code
	}

	//Sending the packet
	if (write(file,buf,(index+1)) != (index+1))
	{
		return I2C_WRITE_FILE_FAILED; //error code
	}

	ret = read_response(file,SET_OUTPUT,buf);
	
	return ret;
}

signed char Toggle_GPO_State(unsigned char GPO_number, unsigned int toggle_time_ms)
{
	unsigned char index=1;
	unsigned char buf[64];
	signed char ret;

	buf[index++] = SET_OUTPUT; //CMD_ID
	buf[index++] = GPO_number; //GPO_NUMBER

	buf[index++] = ( (toggle_time_ms>>8) & 0xFF);
	buf[index++] = (toggle_time_ms & 0xFF);  //toggle time

	buf[index] = 0xFF; //EOF

	buf[0] = index; //Length of the packet

	if(index > MAX_PACKET_SIZE)
	{
		return MAX_BUF_SIZE_EXCEED; //error code
	}

	//Sending the packet
	if (write(file,buf,(index+1)) != (index+1))
	{
		return I2C_WRITE_FILE_FAILED; //error code
	}

	ret = read_response(file,SET_OUTPUT,buf);
	
	return ret;
}


signed char Set_LED_State(unsigned char LED_number, unsigned char State)
{
	unsigned char index=1,i;
	unsigned char buf[64];
	signed char ret;

	buf[index++] = SET_LED_STATE; //CMD_ID
	buf[index++] = LED_number; //LED_NUMBER
	if(HIGH == State)
	{
		buf[index++] = 0xFF;
		buf[index++] = 0xFF;  //Set 0xFFFF for time
	}
	else
	{
		buf[index++] = 0x00;
		buf[index++] = 0x00;  //Set 0x0000 for time
	}

	buf[index] = 0xFF; //EOF

	buf[0] = index; //Length of the packet

	if(index > MAX_PACKET_SIZE)
	{
		return MAX_BUF_SIZE_EXCEED; //error code
	}

	//Sending the packet
	if (write(file,buf,(index+1)) != (index+1))
	{
		return I2C_WRITE_FILE_FAILED; //error code
	}

	ret = read_response(file,SET_LED_STATE,buf);
	
	return ret;
}

signed char Toggle_LED_State(unsigned char LED_number, unsigned int toggle_time_ms)
{
	unsigned char index=1;
	unsigned char buf[64];
	signed char ret;


	buf[index++] = SET_LED_STATE; //CMD_ID
	buf[index++] = LED_number; //LED_NUMBER

	buf[index++] = ( (toggle_time_ms>>8) & 0xFF);
	buf[index++] = (toggle_time_ms & 0xFF);  //toggle time

	buf[index] = 0xFF; //EOF

	buf[0] = index; //Length of the packet

	if(index > MAX_PACKET_SIZE)
	{
		return MAX_BUF_SIZE_EXCEED; //error code
	}
	//Sending the packet
	if (write(file,buf,(index+1)) != (index+1))
	{
		return I2C_WRITE_FILE_FAILED; //error code
	}

	ret = read_response(file,SET_LED_STATE,buf);
	
	return ret;
}


signed char Get_GPO_State(unsigned char GPO_number, unsigned char* State)
{
	unsigned char index=1;
	unsigned char buf[64];
	signed char ret;

	buf[index++] = GET_OUTPUT; //CMD_ID
	buf[index++] = GPO_number; //GPO_NUMBER
	buf[index] = 0xFF; //EOF

	buf[0] = index; //Length of the packet

	if(index > MAX_PACKET_SIZE)
	{
		return MAX_BUF_SIZE_EXCEED; //error code
	}

	//Sending the packet
	if (write(file,buf,(index+1)) != (index+1))
	{
		return I2C_WRITE_FILE_FAILED; //error code
	}

	ret = read_response(file,GET_OUTPUT,buf);
	if(ret == SUCCESS)
	{
		*State = buf[0];
	}
	
	return ret;
}


signed char Get_GPI_State(unsigned char GPI_number, unsigned char* State)
{
	unsigned char index=1;
	unsigned char buf[64];
	signed char ret;

	buf[index++] = GET_INPUT; //CMD_ID
	buf[index++] = GPI_number; //GPI_NUMBER
	buf[index] = 0xFF; //EOF

	buf[0] = index; //Length of the packet

	if(index > MAX_PACKET_SIZE)
	{
		return MAX_BUF_SIZE_EXCEED; //error code
	}

	//Sending the packet
	if (write(file,buf,(index+1)) != (index+1))
	{
		return I2C_WRITE_FILE_FAILED; //error code
	}

	ret = read_response(file,GET_INPUT,buf);
	if(ret == SUCCESS)
	{
		*State = buf[0];
	}
	
	return ret;
}


signed char Set_Strobe_Mode(unsigned char Strobe_number, unsigned char mode)
{
	unsigned char index=1;
	unsigned char buf[64];
	signed char ret;

	buf[index++] = SET_STROBE_CONTROL_ON_OFF; //CMD_ID
	buf[index++] = Strobe_number; //STROBE_NUMBER
	buf[index++] = mode;  //Set mode

	buf[index] = 0xFF; //EOF

	buf[0] = index; //Length of the packet

	if(index > MAX_PACKET_SIZE)
	{
		return MAX_BUF_SIZE_EXCEED; //error code
	}

	//Sending the packet
	if (write(file,buf,(index+1)) != (index+1))
	{
		return I2C_WRITE_FILE_FAILED; //error code
	}

	ret = read_response(file,SET_STROBE_CONTROL_ON_OFF,buf);

	return ret;
}


signed char Set_Strobe_Time(unsigned char Strobe_number, unsigned int strobe_time_us)
{
	unsigned char index=1;
	unsigned char buf[64];
	signed char ret;

	buf[index++] = SET_STROBE_TIME; //CMD_ID
	buf[index++] = Strobe_number; //STROBE_NUMBER

	buf[index++] = ( (strobe_time_us>>8) & 0xFF);
	buf[index++] = (strobe_time_us & 0xFF);  //toggle time

	buf[index] = 0xFF; //EOF

	buf[0] = index; //Length of the packet

	if(index > MAX_PACKET_SIZE)
	{
		return MAX_BUF_SIZE_EXCEED; //error code
	}

	//Sending the packet
	if (write(file,buf,(index+1)) != (index+1))
	{
		return I2C_WRITE_FILE_FAILED; //error code
	}

	ret = read_response(file,SET_STROBE_TIME,buf);

	return ret;
}


signed char Get_Strobe_Time(unsigned char Strobe_number, unsigned int* strobe_time_us)
{
	unsigned char index=1;
	unsigned char buf[64];
	signed char ret;

	buf[index++] = GET_STROBE_TIME; //CMD_ID
	buf[index++] = Strobe_number; //STROBE_NUMBER
	buf[index] = 0xFF; //EOF

	buf[0] = index; //Length of the packet

	if(index > MAX_PACKET_SIZE)
	{
		return MAX_BUF_SIZE_EXCEED; //error code
	}

	//Sending the packet
	if (write(file,buf,(index+1)) != (index+1))
	{
		return I2C_WRITE_FILE_FAILED; //error code
	}

	ret = read_response(file,GET_STROBE_TIME,buf);
	if(ret == SUCCESS)
	{
		*strobe_time_us = (buf[1]<<8) + buf[0];
	}

	return ret;
}


signed char Focus_Control(unsigned char direction, unsigned int clk_count)
{
  unsigned char index=1;
  unsigned char buf[64];
  signed char ret;

  buf[index++] = CONTROL_MOTOR; //CMD_ID
  buf[index++] = FOCUS_MOTOR; //MOTOR TYPE

  buf[index++] = direction; //direction
  buf[index++] = ( (clk_count>>8) & 0xFF);
  buf[index++] = (clk_count & 0xFF);  //number of clocks

  buf[index] = 0xFF; //EOF

  buf[0] = index; //Length of the packet

  if(index > MAX_PACKET_SIZE)
  {
    return MAX_BUF_SIZE_EXCEED; //error code
  }

  //Sending the packet
  if (write(file,buf,(index+1)) != (index+1))
  {
    return I2C_WRITE_FILE_FAILED; //error code
  }

  ret = read_response(file,CONTROL_MOTOR,buf);

  return ret;
}


signed char Zoom_Control(unsigned char direction, unsigned int clk_count)
{
  unsigned char index=1;
  unsigned char buf[64];
  signed char ret;

  buf[index++] = CONTROL_MOTOR; //CMD_ID
  buf[index++] = ZOOM_MOTOR; //MOTOR TYPE

  buf[index++] = direction; //direction
  buf[index++] = ( (clk_count>>8) & 0xFF);
  buf[index++] = (clk_count & 0xFF);  //number of clocks

  buf[index] = 0xFF; //EOF

  buf[0] = index; //Length of the packet

  if(index > MAX_PACKET_SIZE)
  {
    return MAX_BUF_SIZE_EXCEED; //error code
  }

  //Sending the packet
  if (write(file,buf,(index+1)) != (index+1))
  {
    return I2C_WRITE_FILE_FAILED; //error code
  }

  ret = read_response(file,CONTROL_MOTOR,buf);

  return ret;
}


signed char Set_Timer_Clock(unsigned int clk_count)
{
  unsigned char index=1;
  unsigned char buf[64];
  signed char ret;

  buf[index++] = SET_TIMER_CLK; //CMD_ID

  buf[index++] = ( (clk_count>>8) & 0xFF);
  buf[index++] = (clk_count & 0xFF);  //number of clocks

  buf[index] = 0xFF; //EOF

  buf[0] = index; //Length of the packet

  if(index > MAX_PACKET_SIZE)
  {
    return MAX_BUF_SIZE_EXCEED; //error code
  }

  //Sending the packet
  if (write(file,buf,(index+1)) != (index+1))
  {
    return I2C_WRITE_FILE_FAILED; //error code
  }

  ret = read_response(file,SET_TIMER_CLK,buf);

  return ret;
}


signed char Get_Timer_Clock(unsigned int* clk_count)
{
  unsigned char index=1;
  unsigned char buf[64];
  signed char ret;

  buf[index++] = GET_TIMER_CLK; //CMD_ID
  buf[index] = 0xFF; //EOF

  buf[0] = index; //Length of the packet

  if(index > MAX_PACKET_SIZE)
  {
    return MAX_BUF_SIZE_EXCEED; //error code
  }

  //Sending the packet
  if (write(file,buf,(index+1)) != (index+1))
  {
    return I2C_WRITE_FILE_FAILED; //error code
  }

  ret = read_response(file,GET_TIMER_CLK,buf);
  if(ret == SUCCESS)
  {
    *clk_count = (buf[1]<<8) + buf[0];
  }

  return ret;
}


signed char Get_FW_Version(unsigned char* version)
{
	unsigned char index=1,i;
	unsigned char buf[64];
	unsigned char read_len;
	signed char ret;
	if(TRUE == g_PrintEnable)
		printf("\nGet_FW_version");
	buf[index++] = GET_FW_VERSION; //CMD_ID
	buf[index] = 0xFF; //EOF

	buf[0] = index; //Length of the packet

	if(index > MAX_PACKET_SIZE)
	{
		//Exceeded maximum packet size
		return MAX_BUF_SIZE_EXCEED; //error code
	}

	//Sending the packet
	if (write(file,buf,(index+1)) != (index+1))
	{
		return I2C_WRITE_FILE_FAILED; //error code
	}

	ret = read_response(file,GET_FW_VERSION,buf);
	
	if(TRUE == g_PrintEnable)
	{
		printf("\ncmd id:0x%x",buf[0]);
		printf("\ncmd id:0x%x",buf[1]);
	}

	if(ret != SUCCESS)
	{
	  return ret;
	}

  version[0] = (buf[0] & 0xF0) >> 4;
  version[1] = buf[0] & 0x0F;
  version[2] = buf[1];

	return SUCCESS;
}

signed char Debug_Print(unsigned char Enable)
{

	if(Enable == TRUE)
	{
		g_PrintEnable = 1;
	}
	else
	{
		g_PrintEnable = 0;
	}

	return SUCCESS;
}

void GetErrorDescription(signed char ErrorCode, char ErrorDescription[]) 
{
	switch(ErrorCode)
	{
		case I2C_FILE_OPEN_FAILED:
					strcpy(ErrorDescription,"wrapper_I2C file opening failed");
					break;
		case I2C_DEVICE_NOT_FOUND:
					strcpy(ErrorDescription,"wrapper_I2C slave device not found");
					break;
		case I2C_WRITE_FILE_FAILED:
					strcpy(ErrorDescription,"wrapper_I2C write failed");
					break;
		case I2C_READ_LEN_FAILED:
					strcpy(ErrorDescription,"wrapper_I2C read length byte failed");
					break;
		case I2C_READ_STATUS_FAILED:
					strcpy(ErrorDescription,"wrapper_I2C read status byte failed");
					break;
		case I2C_READ_DATA_FAILED:
					strcpy(ErrorDescription,"wrapper_I2C read data bytes failed");
					break;
		case MAX_BUF_SIZE_EXCEED:
					strcpy(ErrorDescription,"wrapper_I2C max buffer size exceeded");
					break;
		case INVALID_STROBE_MODE:
					strcpy(ErrorDescription,"fw_Invalid Strobe mode");
					break;
		case INVALID_STROBE_NUMBER:
					strcpy(ErrorDescription,"fw_Invalid Strobe number");
					break;
		case INVALID_GPO_NUMBER:
					strcpy(ErrorDescription,"fw_Invalid GPO number");
					break;
		case INVALID_GPI_NUMBER:
					strcpy(ErrorDescription,"fw_Invalid GPI number");
					break;
		case INVALID_LED_NUMBER:
					strcpy(ErrorDescription,"fw_Invalid LED number");
					break;
		case NOT_SUPPORTED_IN_FW:
					strcpy(ErrorDescription,"fw_feature not supported in FW");
					break;
		case COMMAND_ALREADY_RUNNING:
					strcpy(ErrorDescription,"fw_command already being executed");
					break;
		case INVALID_MOTOR_TYPE:
					strcpy(ErrorDescription,"fw_Invalid motor type");
					break;
		case SUCCESS:
					strcpy(ErrorDescription,"Not an error");
					break;
		default:
					strcpy(ErrorDescription,"Undefined Error");
					break;
		
	}
}


void GetVersion(unsigned int *version_number) 
{
	*version_number = 0x3001;
}

void Close_IO()
{
  close(file);
}
