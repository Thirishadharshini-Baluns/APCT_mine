/**************************************************************************************************/
/*
 * @Company     : Baluns Technologies
 */
/**************************************************************************************************/

#ifndef NUERA_IO_NAYANAM_HSIO_HPP_
#define NUERA_IO_NAYANAM_HSIO_HPP_

#include <pthread.h>

#include "system_configurations/globals.hpp"

#define IP_1	103
#define IP_2	111
#define OP_1	102
#define OP_2	110

#define HSIO_EXPORT_FILE_OPEN_FAILED                -301
#define HSIO_UPDATE_PIN_NO_FAILED                   -302
#define HSIO_VALUE_FILE_OPEN_FAILED                 -303
#define HSIO_DIRECTION_FILE_OPEN_FAILED             -304
#define HSIO_DIRECTION_FILE_WRITE_FAILED            -305
#define HSIO_CONFIGURE_INTERRUPT_FAILED             -306
#define HSIO_CONFIGURE_INTERRUPT_FILE_OPEN_FAILED   -307
#define HSIO_CONFIGURE_INTERRUPT_FILE_WRITE_FAILED  -308
#define HSIO_SET_FILE_OPEN_FAILED                   -309
#define HSIO_SET_FILE_WRITE_FAILED                  -310
#define HSIO_PIN_MONITOR_CONFIG_FAILED              -311
#define HSIO_PIN_MONITOR_FILE_WRITE_FAILED          -312

namespace nuera{

	enum TRIG_EDGE{
		RISING,
		FALLING,
		BOTH
	};

	enum PIN_DIRECTION{
		INPUT,
		OUTPUT
	};

	typedef struct thread_data thread_data;

	class hsio{
		const  char *VALUE = "/sys/class/gpio/gpio%d/value";
		const  char *DIRECTION = "/sys/class/gpio/gpio%d/direction";
		const  char *EDGE = "/sys/class/gpio/gpio%d/edge";
		const  char *ACTIVE = "/sys/class/gpio/gpio%d/active_low";
		const  char *GPIO_EXPORT = "/sys/class/gpio/export";
		const  char *GPIO_UNEXPORT = "/sys/class/gpio/unexport";

	public:
    int value;
		void (*func) (int);
		unsigned int poll_timeout;

		hsio(unsigned int pin_number);
		~hsio();
		int initialize();
		int configure_interrrupt(TRIG_EDGE edge);
		int start_pin_monitor();
		int stop_pin_monitor();
		int set(unsigned int value);
		int get_value(unsigned int *value);
		void shutdown(void);
		volatile bool is_mon_started = false;

	private:
		TRIG_EDGE int_type;
		unsigned int counter;
		unsigned int fd;
		volatile bool is_stop_mon;
		unsigned int pin;
		bool is_input;
		bool is_interrupt;
		pthread_t thread;
		void *tdata;
		pthread_mutex_t lock;
		int set_direction(PIN_DIRECTION direction);
	};

	typedef struct thread_data{
	  hsio *gpio;
		pthread_mutex_t *lock;
		volatile bool *is_stop_mon;
		TRIG_EDGE int_type;
		unsigned int fd;
		unsigned int *counter;
	}thread_data;

}

static void * gpio_poll(void *none);

#endif // NUERA_IO_NAYANAM_HSIO_HPP_
