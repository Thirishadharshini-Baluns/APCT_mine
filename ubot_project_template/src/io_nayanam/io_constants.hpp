/**************************************************************************************************/
/*
 * @Company     : Baluns Technologies
/**************************************************************************************************/

#ifndef NUERA_IO_NAYANAM_IO_CONSTANTS_HPP_
#define NUERA_IO_NAYANAM_IO_CONSTANTS_HPP_


#define I2C_BUS_NUMBER		0x00
#define I2C_SLAVE_ADDRESS	0x48

#define TRUE 			        0x01
#define FALSE 			      0x00
#define MAX_PACKET_SIZE	64

#define HIGH			        0x01
#define LOW			          0x00

#define INPUT1			      0x01
#define INPUT2			      0x02
#define OUTPUT1			      0x01
#define OUTPUT2			      0x02
#define LED1			        0x01
#define LED2			        0x02
#define LED3			        0x03
#define LED4			        0x04
#define STROBE1			      0x01
#define STROBE2			      0x02

#define EXTERNAL_STROBE		0x11
#define MANUAL_STROBE		  0x22
#define TURN_OFF_STROBE		0x33

#define FOCUS_MOTOR       0x01
#define ZOOM_MOTOR        0x02

#define FORWARD           0x01
#define REVERSE           0x00

#define SUCCESS           0x00


#endif // NUERA_IO_NAYANAM_IO_CONSTANTS_HPP_
