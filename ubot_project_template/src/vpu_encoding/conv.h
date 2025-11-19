
#ifndef NUERA_VPU_ENCODING_CONV_H_
#define NUERA_VPU_ENCODING_CONV_H_

#include <stdio.h>
#include <stdint.h>
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>
#include <errno.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/stat.h>
#include "ipu.h"

#include <bayer2rgb/bayer2rgb.h>

#include "vpu_.h"

int init_bayer2rgb(unsigned int width, unsigned int height);
int convert_bayer2rgb(const uint8_t *data_in, uint8_t *data_out);

#endif // NUERA_VPU_ENCODING_CONV_H_
