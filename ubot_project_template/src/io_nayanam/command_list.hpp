/**************************************************************************************************/
/*
 * @Company     : Baluns Technologies
 */
/**************************************************************************************************/

#ifndef NUERA_IO_NAYANAM_COMMAND_LIST_HPP_
#define NUERA_IO_NAYANAM_COMMAND_LIST_HPP_


#define SET_STROBE_CONTROL_ON_OFF   0X01
#define SET_STROBE_TIME             0X02
#define SET_OUTPUT                  0X03
#define GET_OUTPUT                  0X04
#define GET_INPUT                   0X05
#define SET_INPUT_FILTER            0X06
#define CONFIGURE_UART              0X07
#define SEND_UART_DATA              0X08
#define RECV_UART_DATA              0X09
#define DISABLE_UART                0X0A
#define GET_FW_VERSION              0X0B
#define SWITCH_BSL_MODE             0X0C
#define GET_STROBE_TIME             0X0D
#define CONTROL_MOTOR               0X0E
#define GET_EVENTS                  0X0F
#define SET_ERROR_INDICATION        0X10
#define SET_LED_STATE               0X11
#define SET_TIMER_CLK               0X12
#define GET_TIMER_CLK               0X13


#endif // NUERA_IO_NAYANAM_COMMAND_LIST_HPP_
