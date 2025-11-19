/**************************************************************************************************/
/*
 * @Company     : Baluns Technologies
 */
/**************************************************************************************************/

#include "gpio_functions.hpp"

#include <unistd.h>

#include "hsio.hpp"
#include "i2c_wrapper.hpp"
#include "io_constants.hpp"
#include "wrapper_errors.hpp"

using namespace nuera;

unsigned char version_no[3];
signed char ret;
bool init_done;

hsio *trigger = NULL;
hsio *op1 = NULL;
hsio *op2 = NULL;



int Init_IO_Peripheral(std::string *version)
{
  ret = 0;
  int err = 0;

  // initializing native IP_1(trigger) & OP_1 pins
  trigger = new hsio(IP_1);
  op1 = new hsio(14);//linux 26
  op2 = new hsio(26); //linux 20

  exit_hsio();    // to shutdown ongoing sessions

  err = trigger->initialize();
  if(err < 0) {
    printf("Trigger Init failed\n");
    return err;
  }

  err = op1->initialize();
  if(err < 0) {
    printf("OP_1 Init failed\n");
    return err;
  }

  //Initialize Slave Device
  ret = Slave_Init(I2C_BUS_NUMBER,I2C_SLAVE_ADDRESS,TRUE);
  if(ret == SUCCESS)
  {
    init_done = true;
  }
  else
  {
    init_done = false;
    printf("IO_init_failed\n");
    return ret;
  }

  ret = Get_FW_Version(version_no);
  if(ret == SUCCESS)
  {
    char* cversion = reinterpret_cast<char*>(version_no);
    version->append(std::to_string(cversion[0]));
    version->append(".");
    version->append(std::to_string(cversion[1]));
    version->append(".");
    version->append(std::to_string(cversion[2]));
    return 0;
  }
  else
  {
    printf("Get_FW_version failed, Retrying\n");
    ret = Get_FW_Version(version_no);
    if(ret == SUCCESS)
    {
      char* cversion = reinterpret_cast<char*>(version_no);
      version->append(std::to_string(cversion[0]));
      version->append(".");
      version->append(std::to_string(cversion[1]));
      version->append(".");
      version->append(std::to_string(cversion[2]));
      return 0;
    }
    else
    {
      printf("Get_FW_version failed\n");
      return ret;
    }
  }

  return 0;
}

int Init_Trigger(void (*callback_function) (int), bool trigger_mode)
{
  int err = 0;
  err += trigger->configure_interrrupt(RISING); //use trigger callback
  trigger->func = callback_function;
  if(trigger_mode)
    err += trigger->start_pin_monitor();
  std::cout << "trigger initialized" << std::endl;
  return err;
}

void Start_Trigger_Monitor()
{
  trigger->start_pin_monitor();
}

void Stop_Trigger_Monitor()
{
  trigger->stop_pin_monitor();
}

int Check_GPI_1_Active_State(unsigned char state)
{
  ret = 0;
  if(init_done)
  {
    ret = Get_GPI_State(INPUT1, &state);
    if(ret == SUCCESS)
      return 0;
    else
      return ret;
  }
  return IO_INIT_FAILED;
}

int Check_GPI_2_Active_State(unsigned char state)
{
  ret = 0;
  if(init_done)
  {
    ret = Get_GPI_State(INPUT2, &state);
    if(ret == SUCCESS)
      return 0;
    else
      return ret;
  }
  return IO_INIT_FAILED;
}

int Set_GPO_1_HIGH()
{
	return op1->set(1);
}

int Set_GPO_1_LOW()
{
	return op1->set(0);
}

int Toggle_GPO_1(unsigned int time_ms)
{

  int time_us = time_ms*1000;
  std::cout<<"entering to the GPOI"<<std::endl;
  if(op1->value == 1) {
    op1->set(0);
    usleep(time_us);
    op1->set(1);
  }
  else {
    op1->set(1);
    usleep(time_us);
    op1->set(0);
  }
  return 0;
}

int Check_GPO_1_Active_State(unsigned char state)
{
  // TODO: implement sequence to read GPO_1 state
  return 0;
}

int Set_GPO_2_HIGH()
{
  ret = 0;
  if(init_done)
  {
    ret = Set_GPO_State(OUTPUT2,HIGH);
    if(ret == SUCCESS)
      return 0;
    else
      return ret;
  }
  return IO_INIT_FAILED;
}

int Set_GPO_2_LOW()
{
  ret = 0;
  if(init_done)
  {
    ret = Set_GPO_State(OUTPUT2,LOW);
    if(ret == SUCCESS)
      return 0;
    else
      return ret;
  }
  return IO_INIT_FAILED;
}

int Toggle_GPO_2(unsigned int time_ms)
{
	  std::cout<<"entering to the GPO2"<<std::endl;

  ret = 0;
  if(init_done)
  {
    ret = Toggle_GPO_State(OUTPUT2,time_ms);
    if(ret == SUCCESS)
      return 0;
    else
      return ret;
  }
  return IO_INIT_FAILED;
}

int Check_GPO_2_Active_State(unsigned char state)
{
  ret = 0;
  if(init_done)
  {
    ret = Get_GPO_State(OUTPUT2, &state);
    if(ret == SUCCESS)
      return 0;
    else
      return ret;
  }
  return IO_INIT_FAILED;
}

int Set_SYS_R_LED_ON()
{
  ret = 0;
  if(init_done)
  {
    ret = Set_LED_State(LED1, HIGH);
    if(ret == SUCCESS)
      return 0;
    else
      return ret;
  }
  return IO_INIT_FAILED;
}

int Set_SYS_R_LED_OFF()
{
  ret = 0;
  if(init_done)
  {
    ret = Set_LED_State(LED1, LOW);
    if(ret == SUCCESS)
      return 0;
    else
      return ret;
  }
  return IO_INIT_FAILED;
}

int Toggle_SYS_R_LED(unsigned int time_ms)
{
  ret = 0;
  if(init_done)
  {
    ret = Toggle_LED_State(LED1, time_ms);
    if(ret == SUCCESS)
      return 0;
    else
      return ret;
  }
  return IO_INIT_FAILED;
}

int Set_SYS_G_LED_ON()
{
  ret = 0;
  if(init_done)
  {
    ret = Set_LED_State(LED2, HIGH);
    if(ret == SUCCESS)
      return 0;
    else
      return ret;
  }
  return IO_INIT_FAILED;
}

int Set_SYS_G_LED_OFF()
{
  ret = 0;
  if(init_done)
  {
    ret = Set_LED_State(LED2, LOW);
    if(ret == SUCCESS)
      return 0;
    else
      return ret;
  }
  return IO_INIT_FAILED;
}

int Toggle_SYS_G_LED(unsigned int time_ms)
{
  ret = 0;
  if(init_done)
  {
    ret = Toggle_LED_State(LED2, time_ms);
    if(ret == SUCCESS)
      return 0;
    else
      return ret;
  }
  return IO_INIT_FAILED;
}

int Set_USR_R_LED_ON()
{
  ret = 0;
  if(init_done)
  {
    ret = Set_LED_State(LED3, HIGH);
    if(ret == SUCCESS)
      return 0;
    else
      return ret;
  }
  return IO_INIT_FAILED;
}

int Set_USR_R_LED_OFF()
{
  ret = 0;
  if(init_done)
  {
    ret = Set_LED_State(LED3, LOW);
    if(ret == SUCCESS)
      return 0;
    else
      return ret;
  }
  return IO_INIT_FAILED;
}

int Toggle_USR_R_LED(unsigned int time_ms)
{
  ret = 0;
  if(init_done)
  {
    ret = Toggle_LED_State(LED3, time_ms);
    if(ret == SUCCESS)
      return 0;
    else
      return ret;
  }
  return IO_INIT_FAILED;
}

int Set_USR_G_LED_ON()
{
  ret = 0;
  if(init_done)
  {
    ret = Set_LED_State(LED4, HIGH);
    if(ret == SUCCESS)
      return 0;
    else
      return ret;
  }
  return IO_INIT_FAILED;
}

int Set_USR_G_LED_OFF()
{
  ret = 0;
  if(init_done)
  {
    ret = Set_LED_State(LED4, LOW);
    if(ret == SUCCESS)
      return 0;
    else
      return ret;
  }
  return IO_INIT_FAILED;
}

int Toggle_USR_G_LED(unsigned int time_ms)
{
  ret = 0;
  if(init_done)
  {
    ret = Toggle_LED_State(LED4, time_ms);
    if(ret == SUCCESS)
      return 0;
    else
      return ret;
  }
  return IO_INIT_FAILED;
}

int Set_Strobe_1_Mode_EXTERNAL()
{
  ret = 0;
  if(init_done)
  {
    ret = Set_Strobe_Mode(STROBE1, EXTERNAL_STROBE);
    if(ret == SUCCESS)
      return 0;
    else
      return ret;
  }
  return IO_INIT_FAILED;
}

int Set_Strobe_1_Mode_MANUAL()
{
  ret = 0;
  if(init_done)
  {
    ret = Set_Strobe_Mode(STROBE1, MANUAL_STROBE);
    if(ret == SUCCESS)
      return 0;
    else
      return ret;
  }
  return IO_INIT_FAILED;
}

int Set_Strobe_1_OFF()
{
  ret = 0;
  if(init_done)
  {
    ret = Set_Strobe_Mode(STROBE1,TURN_OFF_STROBE);
    if(ret == SUCCESS)
      return 0;
    else
      return ret;
  }
  return IO_INIT_FAILED;
}

int Set_Strobe_1_Manual_TIME(unsigned int time_us)
{
  ret = 0;
  if(init_done)
  {
    ret = Set_Strobe_Time(STROBE1, time_us);
    if(ret == SUCCESS)
      return 0;
    else
      return ret;
  }
  return IO_INIT_FAILED;
}

int Get_Strobe_1_Manual_TIME(unsigned int time_us)
{
  ret = 0;
  if(init_done)
  {
    ret = Get_Strobe_Time(STROBE1, &time_us);
    if(ret == SUCCESS)
      return 0;
    else
      return ret;
  }
  return IO_INIT_FAILED;
}

int Set_Strobe_2_Mode_EXTERNAL()
{
  ret = 0;
  if(init_done)
  {
    ret = Set_Strobe_Mode(STROBE2,EXTERNAL_STROBE);
    if(ret == SUCCESS)
      return 0;
    else
      return ret;
  }
  return IO_INIT_FAILED;
}

int Set_Strobe_2_Mode_MANUAL()
{
  ret = 0;
  if(init_done)
  {
    ret = Set_Strobe_Mode(STROBE2,MANUAL_STROBE);
    if(ret == SUCCESS)
      return 0;
    else
      return ret;
  }
  return IO_INIT_FAILED;
}

int Set_Strobe_2_OFF()
{
  ret = 0;
  if(init_done)
  {
    ret = Set_Strobe_Mode(STROBE2,TURN_OFF_STROBE);
    if(ret == SUCCESS)
      return 0;
    else
      return ret;
  }
  return IO_INIT_FAILED;
}

int Set_Strobe_2_Manual_TIME(unsigned int time_us)
{
  ret = 0;
  if(init_done)
  {
    ret = Set_Strobe_Time(STROBE2, time_us);
    if(ret == SUCCESS)
      return 0;
    else
      return ret;
  }
  return IO_INIT_FAILED;
}

int Get_Strobe_2_Manual_TIME(unsigned int time_us)
{
  ret = 0;
  if(init_done)
  {
    ret = Get_Strobe_Time(STROBE2, &time_us);
    if(ret == SUCCESS)
      return 0;
    else
      return ret;
  }
  return IO_INIT_FAILED;
}

int focus_rvrs(unsigned int steps)
{
  ret = 0;
  if(init_done)
  {
    ret = Focus_Control(REVERSE, steps);
    if(ret == SUCCESS)
      return 0;
    else
      return ret;
  }
  return IO_INIT_FAILED;
}

int zoom_frwd(unsigned int steps)
{
  ret = 0;
  if(init_done)
  {
    ret = Zoom_Control(FORWARD, steps);
    if(ret == SUCCESS)
      return 0;
    else
      return ret;
  }
  return IO_INIT_FAILED;
}

int zoom_rvrs(unsigned int steps)
{
  ret = 0;
  if(init_done)
  {
    ret = Zoom_Control(REVERSE, steps);
    if(ret == SUCCESS)
      return 0;
    else
      return ret;
  }
  return IO_INIT_FAILED;
}

void exit_hsio()
{
  trigger->stop_pin_monitor();
  trigger->shutdown();
  op1->shutdown();
}

void Shut_Down_Gpio()
{
  Close_IO();
  exit_hsio();
  if(trigger != NULL)
    free(trigger);
  if(op1 != NULL)
    free(op1);
}
