/**************************************************************************************************/
/*
 * @Company     : Soliton Technologies Pvt. Ltd.
 * @Project     : NUERA
 * @Module      : serial
 * @Author      : Viswakumaran Boopathi
 * @Class       : SerialCommunication
 * @Description : A class to provide serial read/write functionalities
 */
/**************************************************************************************************/

#include "serial.hpp"

#include <unistd.h>   /* UNIX standard function definitions */
#include <fcntl.h>    /* File control definitions */
#include <termios.h>  /* POSIX terminal control definitions */


SerialCommunication::SerialCommunication() {
  fd            = 0;
  baud_rate     = BR115200;
  parity        = NO_PARITY;
  bits          = eight;
  stop_bits     = one;
  flow_control  = NONE;
  should_block  = false;
  is_port_open  = false;
  port_name     = "/dev/ttymxc1";//ssk serial
  open_port();
}

SerialCommunication::~SerialCommunication() {
  close_port();
}

int SerialCommunication::open_port() {
  char* portname = port_name;
  fd = open (portname, O_RDWR | O_NOCTTY | O_NDELAY);
  if (fd < 0) {
    printf("error %d opening %s: %s\n", errno, portname, strerror (errno));
    is_port_open = false;
    return SERIAL_PORT_OPEN_FAILED;
  }

  is_port_open = true;
  return 0;
}

int SerialCommunication::set_attributes(int _baud_rate, int _parity, int _bits, int _stopbit,
                                                                                int _flowcontrol) {
  baud_rate     = _baud_rate;
  parity        = _parity;
  bits          = _bits;
  stop_bits     = _stopbit;
  flow_control  = _flowcontrol;

  if(is_port_open) {
    struct termios tty;
    memset (&tty, 0, sizeof tty);
    if (tcgetattr (fd, &tty) != 0)
      return SERIAL_GET_ATTR_FAILED;

    // selecting the baud rate
    switch(baud_rate) {
      case BR300:
        cfsetospeed (&tty, B300);
        cfsetispeed (&tty, B300);
        break;

      case BR600:
        cfsetospeed (&tty, B600);
        cfsetispeed (&tty, B600);
        break;

      case BR1200:
        cfsetospeed (&tty, B1200);
        cfsetispeed (&tty, B1200);
        break;

      case BR2400:
        cfsetospeed (&tty, B2400);
        cfsetispeed (&tty, B2400);
        break;

      case BR4800:
        cfsetospeed (&tty, B4800);
        cfsetispeed (&tty, B4800);
        break;

      case BR9600:
        cfsetospeed (&tty, B9600);
        cfsetispeed (&tty, B9600);
        break;

      case BR19200:
        cfsetospeed (&tty, B19200);
        cfsetispeed (&tty, B19200);
        break;

      case BR38400:
        cfsetospeed (&tty, B38400);
        cfsetispeed (&tty, B38400);
        break;

      case BR57600:
        cfsetospeed (&tty, B57600);
        cfsetispeed (&tty, B57600);
        break;

      case BR115200:
      default:
        cfsetospeed (&tty, B115200);
        cfsetispeed (&tty, B115200);
        break;

      case BR230400:
        cfsetospeed (&tty, B230400);
        cfsetispeed (&tty, B230400);
        break;

      case BR460800:
        cfsetospeed (&tty, B460800);
        cfsetispeed (&tty, B460800);
        break;

      case BR500000:
        cfsetospeed (&tty, B500000);
        cfsetispeed (&tty, B500000);
        break;

      case BR576000:
        cfsetospeed (&tty, B576000);
        cfsetispeed (&tty, B576000);
        break;

      case BR921600:
        cfsetospeed (&tty, B921600);
        cfsetispeed (&tty, B921600);
        break;

      case BR1000000:
        cfsetospeed (&tty, B1000000);
        cfsetispeed (&tty, B1000000);
        break;
    }

    // selecting character bit size
    switch(bits) {
      case five:
        tty.c_cflag = (tty.c_cflag & ~CSIZE) | CS5;    // 8-bit chars
        break;

      case six:
        tty.c_cflag = (tty.c_cflag & ~CSIZE) | CS6;    // 8-bit chars
        break;

      case seven:
        tty.c_cflag = (tty.c_cflag & ~CSIZE) | CS7;    // 8-bit chars
        break;

      case eight:
      default:
        tty.c_cflag = (tty.c_cflag & ~CSIZE) | CS8;    // 8-bit chars
        break;
    }

                                                   // disable IGNBRK for mismatched speed tests;
                                                   // otherwise receive break as \000 chars
    tty.c_iflag &= ~IGNBRK;                        // disable break processing
    tty.c_lflag = 0;                               // no signaling chars, no echo,
                                                   // no canonical processing
    tty.c_oflag = 0;                               // no remapping, no delays
    tty.c_cc[VMIN]  = 0;                           // read doesn't block
    tty.c_cc[VTIME] = 5;                           // 0.5 seconds read timeout

    tty.c_cflag |= (CLOCAL | CREAD);               // ignore modem controls,
                                                   // enable reading
    // selecting parity
    switch(parity) {
      case NO_PARITY:
      default:
        tty.c_cflag &= ~PARENB;
        break;

      case ODD:
        tty.c_cflag |= PARENB;
        tty.c_cflag |= PARODD;
        break;

      case EVEN:
        tty.c_cflag |= PARENB;
        tty.c_cflag &= ~PARODD;
        break;
    }

    // selecting flow control
    switch(flow_control) {
      case NONE:
      default:
        tty.c_cflag &= ~CRTSCTS;
        tty.c_iflag &= ~(IXON | IXOFF | IXANY);
        break;

      case RTSCTS:
        tty.c_cflag |= CRTSCTS;    /* Also called CRTSCTS */
        tty.c_iflag &= ~(IXON | IXOFF | IXANY);
        break;

      case XONXOFF:
        tty.c_iflag |= (IXON | IXOFF | IXANY);
        tty.c_cflag &= ~CRTSCTS;
        break;
    }

    // selecting stop bits
    switch(stop_bits) {
      case one:
        tty.c_cflag &= ~CSTOPB;
        break;

      case two:
        tty.c_cflag |= CSTOPB;
    }

    tty.c_cc[VMIN]  = should_block ? 1 : 0;
    tty.c_cc[VTIME] = 20;                          // 2 seconds read timeout

    if (tcsetattr (fd, TCSANOW, &tty) != 0)
      return SERIAL_SET_ATTR_FAILED;

    return 0;
  }
  return SERIAL_PORT_OPEN_FAILED;
}

int SerialCommunication::write_data(char* tx_buf,  int size) {
  if(is_port_open) {
    return write (fd, tx_buf, size);
  }
  return SERIAL_PORT_OPEN_FAILED;
}

int SerialCommunication::read_data(char* rx_buf,  int size) {
  if(is_port_open) {
    int bytes;
    int result = 0;
    for (int i = 0; i < size; i += bytes) {
      if ((bytes = read (fd, rx_buf, size)) < 0) {
        return bytes;
      }
      result += bytes;
    }
    return result;
  }
  return SERIAL_PORT_OPEN_FAILED;
}

int SerialCommunication::close_port() {
  if(close(fd) != 0 )
    return SERIAL_CLOSE_PORT_FAILED;

  return 0;
}
