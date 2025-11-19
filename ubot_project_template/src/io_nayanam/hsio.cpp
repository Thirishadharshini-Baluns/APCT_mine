/**************************************************************************************************/
/*
 * @Company     : Baluns Technologies
 */
/**************************************************************************************************/

#include "hsio.hpp"

#include <unistd.h>
#include <fcntl.h>
#include <poll.h>

using namespace std;
using namespace nuera;


hsio::hsio(unsigned int pin_number)
{
  fd = -1;
  is_input = false;
  is_stop_mon = false;
  is_interrupt = false;
  int_type = RISING;
  thread = 0;
  counter = 0;
  func = NULL;
  tdata = NULL;
  poll_timeout = 100;
  value = 0;
  pin = pin_number;

}

int hsio::initialize()
{
  int id = open(GPIO_EXPORT, O_WRONLY);
  char buffer[3] = {'\n'};
  if(id < 0) {
    std::cout << pin << " hsio export file open failed" << std::endl;
    return HSIO_EXPORT_FILE_OPEN_FAILED;
  }

  sprintf(buffer, "%d", pin);
  int len = write(id,  buffer, sizeof(buffer));
  close(id);
  if(len <= 0 ) {
    std::cout << pin << " hsio update pin number failed" << std::endl;
    return HSIO_UPDATE_PIN_NO_FAILED;
  }

  char file_buffer[50]= {'\n'};
  sprintf(file_buffer, VALUE, pin);
  id = open(file_buffer, O_RDONLY);
  if(id < 0) {
    std::cout << pin << " hsio value file open failed" << std::endl;
    return HSIO_VALUE_FILE_OPEN_FAILED;
  }

  close(id);
  int err = 0;
  if(pin == IP_1)
    err = set_direction(INPUT);
  else if(pin == OP_1)
    err = set_direction(OUTPUT);

  pthread_mutex_init(&lock, NULL);
  return err;
}

/*
 * Sets pin direction as Input or Output
 * @params :  direct : INPUT or OUTPUT (enum PIN_DIRECTION)
 */
int hsio::set_direction(PIN_DIRECTION direct)
{
  char file_buffer[50] = {'\n'};
  sprintf(file_buffer, DIRECTION, pin);
  int id = open(file_buffer, O_WRONLY);
  int len = -1;
  if(id < 0)
    return HSIO_DIRECTION_FILE_OPEN_FAILED;
  else
  {
    switch (direct)
    {
      case OUTPUT:
        len =write(id, "out", 3);
        is_input = false;
        break;
      case INPUT:
      default:
        len = write(id, "in", 2);
        is_input = true;
        break;
    }
  }
  close(id);
  if(len < 0)
  {
    cout << "File write failed\n";
    return HSIO_DIRECTION_FILE_WRITE_FAILED;
  }
  is_interrupt = false;
  return 0;
}

/*
 *  Sets pin interrupt type based on edge of signal
 *  @params: edge : TRIG_EDGE enum
 */
int hsio::configure_interrrupt(TRIG_EDGE edge)
{
  if(!is_input)
  {
    cout << "PIN is configured as output. Cannot be used as INPUT\n";
    return HSIO_CONFIGURE_INTERRUPT_FAILED;
  }
  char file_buffer[50] = {'\n'};
  sprintf(file_buffer, EDGE, pin);
  int id = open(file_buffer, O_WRONLY);
  int len = -1;
  if(id < 0)
  {
    cout << "FILE Open error\n";
    return HSIO_CONFIGURE_INTERRUPT_FILE_OPEN_FAILED;
  }
  else
  {
    switch (edge)
    {
      case FALLING:
        len = write(id, "falling", 7);
        break;
      case BOTH:
        len = write(id, "both", 4);
        break;
      case RISING:
      default:
        len = write(id, "rising", 6);
        break;
    }
  }
  close(id);
  if(len <= 0)
  {
    cout << "File write failed\n";
    return HSIO_CONFIGURE_INTERRUPT_FILE_WRITE_FAILED;
  }
  is_interrupt = true;
  int_type = edge;
  return 0;
}

/*
 * Sets pin value to high or low
 * @params: value : either 1 or 0
 * 								1 for high
 * 								0 for low
 */
int hsio::set(unsigned int value)
{
  char file_buffer[50] = {'\n'};
  sprintf(file_buffer, VALUE, pin);
  int id = open(file_buffer, O_WRONLY);
  if(id <=0)
  {
    cout << "Pin: " << pin << ", FIle open failed" << std::endl;
    return HSIO_SET_FILE_OPEN_FAILED;
  }
  char buffer[3] = {'\n'};
  if(value <= 0)
    value = 0;
  else
    value = 1;

  sprintf(buffer, "%d", value);
  int len = write(id, &buffer, sizeof(buffer));
  close(id);
  if(len <= 0)
  {
    cout << "File write failed \n";
    return HSIO_SET_FILE_WRITE_FAILED;
  }
  this->value = value;
  return 0;
}

/*
 * Gets the current state of the pin
 * @params: Reference to variable to get the value
 */
int hsio::get_value(unsigned int *value)
{
  char buf [2] ={'\0'};;
  char file_buffer[50] = {'\n'};
  sprintf(file_buffer, VALUE, pin);
  int id = open(file_buffer, O_RDONLY);
  if(id <=0)
  {
    cout << "FIle open failed\n";
    return -1;
  }
  int len = read(id, buf, sizeof(buf));
  close(id);
  if(len <= 0)
  {
    cout << "File write failed \n";
    return -1;
  }
  buf[len? len-1 : 0] = 0;
  *value = atoi(buf);
  return 0;
}

/*
 * Starts the pin monitoring operation. Used in conjunction with interrupt configuration
 * starts a new thread and poll for value change .
 */
int hsio::start_pin_monitor()
{
  counter = 0;
  is_stop_mon = false;
  if(!is_input or !is_interrupt)
  {
    cout << "Pin is not configured for input\n";
    return HSIO_PIN_MONITOR_CONFIG_FAILED;
  }
  char file_buffer[50] = {'\n'};
  sprintf(file_buffer, VALUE, pin);
  int id = open(file_buffer, O_RDONLY);
  if(id < 0){
    cout << "File open failed\n";
    return HSIO_PIN_MONITOR_FILE_WRITE_FAILED;
  }
  fd = id;
  tdata = malloc(sizeof(thread_data));
  ((thread_data*)tdata)->gpio = this;
  ((thread_data*)tdata)->lock = &lock;
  ((thread_data*)tdata)->is_stop_mon = &is_stop_mon;
  ((thread_data*)tdata)->counter= &counter;
  ((thread_data*)tdata)->int_type = int_type;
  ((thread_data*)tdata)->fd = fd;

  pthread_attr_t attr;
  cpu_set_t hsio_cpu;
  pthread_attr_init(&attr);

  CPU_ZERO(&hsio_cpu);
  CPU_SET(3, &hsio_cpu); // very high priority as sync is req bw sensor and processor
  pthread_attr_setaffinity_np(&attr, sizeof(cpu_set_t), &hsio_cpu);

  pthread_create(&thread, &attr, gpio_poll, tdata);
  is_mon_started = true;
  return 0;
}

void *gpio_poll(void *none)
{
  struct thread_data *data = (struct thread_data*)none;
  hsio *gpio = data->gpio;
  pthread_mutex_t *lock = data->lock;
  char buffer[2] = {0};
  int value = -1;
  int c = 0, rz = 0;
  struct pollfd my_poll;
  my_poll.fd = data->fd;
  my_poll.events = POLLPRI;
  my_poll.revents = 0;
  c = poll(&my_poll, 1,  1000); //dummy read for first interrupt config
  lseek(my_poll.fd, 0, SEEK_SET);
  rz = read(my_poll.fd, buffer, sizeof(buffer));

  SPRINT("Poll started");
  while(1)
  {
    pthread_mutex_lock(lock);
    if(*data->is_stop_mon){
      pthread_mutex_unlock(lock);
      break;
    }
    pthread_mutex_unlock(lock);
    if ((c = poll(&my_poll, 1,  1000)) < 0)
    {
      //Poll failed after timeout. continue
      //	perror("poll()");
      continue;
    }
    if (my_poll.revents & POLLPRI)
    {
      lseek(my_poll.fd, 0, SEEK_SET);
      rz = read(my_poll.fd, buffer, sizeof(buffer));

      if(data->int_type == RISING) // && value == 1)
      {
        *data->counter += 1;
        if(gpio->func != NULL)
        {
          gpio->func((int)*data->counter);
        }
      }
    }
  }
  SPRINT("Poll closed");
}

/*
 * Stops the pin monitoring operation. Used in conjunction with interrupt configuration
 */
int hsio::stop_pin_monitor(void)
{
  if(is_mon_started)
  {
    if(!is_interrupt or !is_input)
      return 0;
    pthread_mutex_lock(&lock);
    is_stop_mon = true;
    pthread_mutex_unlock(&lock);
    usleep(100000);
    pthread_join(thread, NULL);
    close(fd);
    is_mon_started = false;
  }
  return 0;
}

void hsio::shutdown(void)
{
  stop_pin_monitor();
  int id = open(GPIO_UNEXPORT, O_WRONLY);
  if(id > 0)
  {
    std::cout << "closing_hsio: " << pin << std::endl;
    char buffer[3] = {'\0'};
    sprintf(buffer, "%d", pin);
    write(id, buffer, sizeof(buffer));
    close(id);
  }
  free(tdata);
}

hsio::~hsio()
{
  shutdown();
  pthread_mutex_destroy(&lock);
}
