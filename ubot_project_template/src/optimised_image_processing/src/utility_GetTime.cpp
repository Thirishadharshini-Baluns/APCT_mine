/*
 * utility_GetTime.cpp
 *
 *  Created on: 08-Nov-2017
 *      Author: chrysolin
 */

#include <iostream>
#include "sys/time.h"

double GetTime()
{
	timeval t1;
	gettimeofday(&t1, NULL);
	return t1.tv_sec + t1.tv_usec / 1000000.0;
}
