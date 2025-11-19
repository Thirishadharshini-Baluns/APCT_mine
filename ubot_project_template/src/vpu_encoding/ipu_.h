#ifndef NUERA_VPU_ENCODING_IPU_H_
#define NUERA_VPU_ENCODING_IPU_H_
#include "ipu.h"

struct ipu_data{
	int fd;
	struct ipu_task task;
	unsigned int sizei, sizeo;
	void *buf_in, *buf_out;
};



struct ipu_data* init_ipu(unsigned int width, unsigned int height);

int convert_ipu(struct ipu_data *ipu_data);

void reinit_ipu(unsigned int width, unsigned int height, struct ipu_data *ipudata);

int release_ipu(struct ipu_data *ipu_data);

#endif // NUERA_VPU_ENCODING_IPU_H_
