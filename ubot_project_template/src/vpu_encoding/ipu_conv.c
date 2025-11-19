
#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>
#include <errno.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/stat.h>
#include "ipu.h"

#include "ipu_.h"

static unsigned int fmt_to_bpp(unsigned int pixelformat)
{
	unsigned int bpp;
 
  switch (pixelformat)
  {
    case IPU_PIX_FMT_RGB565:
    /*interleaved 422*/
    case IPU_PIX_FMT_YUYV:
    case IPU_PIX_FMT_UYVY:
    /*non-interleaved 422*/
    case IPU_PIX_FMT_YUV422P:
    case IPU_PIX_FMT_YVU422P:
      bpp = 16;
      break;
    case IPU_PIX_FMT_BGR24:
    case IPU_PIX_FMT_RGB24:
    case IPU_PIX_FMT_YUV444:
    case IPU_PIX_FMT_YUV444P:
      bpp = 24;
      break;
    case IPU_PIX_FMT_BGR32:
    case IPU_PIX_FMT_BGRA32:
    case IPU_PIX_FMT_RGB32:
    case IPU_PIX_FMT_RGBA32:
    case IPU_PIX_FMT_ABGR32:
      bpp = 32;
      break;
    /*non-interleaved 420*/
    case IPU_PIX_FMT_YUV420P:
    case IPU_PIX_FMT_YVU420P:
    case IPU_PIX_FMT_YUV420P2:
    case IPU_PIX_FMT_NV12:
    case IPU_PIX_FMT_TILED_NV12:
      bpp = 12;
      break;
    default:
      bpp = 8;
      break;
  }
  return bpp;
}

struct ipu_data* init_ipu(unsigned int width, unsigned int height){

  int ret = 0;

  struct ipu_data *ipu_data = (struct ipu_data*)malloc(sizeof(struct ipu_data));

  ipu_data->fd = open("/dev/mxc_ipu", O_RDWR, 0);
  if(ipu_data->fd < 0) {
    printf("ipu opening failed\n");
    return NULL;
  }

  //Add input information and create memory for that
  ipu_data->task.input.width = width;
  ipu_data->task.input.height = height;
  ipu_data->task.input.format = IPU_PIX_FMT_BGR24;
  ipu_data->sizei = ipu_data->task.input.paddr = ipu_data->task.input.width * ipu_data->task.input.height
    * fmt_to_bpp(ipu_data->task.input.format)/8;

  ret = ioctl(ipu_data->fd, IPU_ALLOC, &ipu_data->task.input.paddr);
  if (ret < 0) {
    printf("ioctl IPU_ALLOC fail: (errno = %d)\n", errno);
    goto err;
  }

  ipu_data->buf_in = mmap(0, ipu_data->sizei, PROT_READ | PROT_WRITE, MAP_SHARED, ipu_data->fd, ipu_data->task.input.paddr);
  if (!ipu_data->buf_in) {
    printf("mmap fail\n");
    goto err;
  }

  ipu_data->task.output.width = width;
  ipu_data->task.output.height = height;
  ipu_data->task.output.format = IPU_PIX_FMT_YUV444P;
  ipu_data->sizeo = ipu_data->task.output.paddr = ipu_data->task.output.width * ipu_data->task.output.height
    * fmt_to_bpp(ipu_data->task.output.format)/8;

  //allocate ipu memory for output
  ret = ioctl(ipu_data->fd, IPU_ALLOC, &ipu_data->task.output.paddr);
  if (ret < 0) {
    printf("ioctl ipu_alloc fail\n");
    goto err;
  }

  //Get handle for allocated memory
  ipu_data->buf_out = mmap(0, ipu_data->sizeo, PROT_READ | PROT_WRITE, MAP_SHARED, ipu_data->fd, ipu_data->task.output.paddr);

  if (!ipu_data->buf_out) {
    printf("mmap fail\n");
    goto err;
  }

  printf("IPU ######## \nip=%d,%d,%d,%d \nop=%d,%d,%d\n", ipu_data->task.input.width, ipu_data->task.input.height, ipu_data->sizei, 3/*channels*/, ipu_data->task.output.width, ipu_data->task.output.height, ipu_data->sizeo);

  return ipu_data;
err:
  printf("IPU init failed\n");
  release_ipu(ipu_data);
  return NULL;
}

void reinit_ipu(unsigned int width, unsigned int height, struct ipu_data *ipudata){
	int ret = 0;
	if (ipudata->buf_out) {
		if(munmap(ipudata->buf_out, ipudata->sizeo) < 0){
			printf("Munmap failed %d\n", errno);
		}
	}
	if (ipudata->buf_in) {
		if(munmap(ipudata->buf_in, ipudata->sizei) < 0){
			printf("Munmap failed %d\n", errno);
		}
	}
	if (ipudata->task.output.paddr && ipudata->fd > 0) {
		if(ioctl(ipudata->fd, IPU_FREE, &ipudata->task.output.paddr) < 0){
			printf("IPU FREE error %d\n", errno);
		}
	}
	if (ipudata->task.input.paddr && ipudata->fd > 0){
		if(ioctl(ipudata->fd, IPU_FREE, &ipudata->task.input.paddr) < 0){
			printf("IPU FREE error %d\n", errno);
		}
	}

	//Add input information and create memory for that
	ipudata->task.input.width = width;
	ipudata->task.input.height = height;
	ipudata->task.input.crop.w = 0;
	ipudata->task.input.crop.h = 0;
	ipudata->task.input.crop.pos.x = 0;
	ipudata->task.input.crop.pos.y = 0;
	ipudata->task.input.format = IPU_PIX_FMT_BGR24;
	ipudata->sizei = ipudata->task.input.paddr = ipudata->task.input.width * ipudata->task.input.height
		* fmt_to_bpp(ipudata->task.input.format)/8;

	ret = ioctl(ipudata->fd, IPU_ALLOC, &ipudata->task.input.paddr);
	if (ret < 0) {
		printf("ioctl IPU_ALLOC fail: (errno = %d)\n", errno);
		goto err;
	}

	ipudata->buf_in = mmap(0, ipudata->sizei, PROT_READ | PROT_WRITE,
		MAP_SHARED, ipudata->fd, ipudata->task.input.paddr);
	if (!ipudata->buf_in) {
		printf("mmap fail\n");
		goto err;
	}


	ipudata->task.output.width = width;
	ipudata->task.output.height = height;
	ipudata->task.output.crop.w = 0;
	ipudata->task.output.crop.h = 0;
	ipudata->task.output.crop.pos.x = 0;
	ipudata->task.output.crop.pos.y = 0;
	ipudata->task.output.format = IPU_PIX_FMT_YUV444P;
	ipudata->sizeo = ipudata->task.output.paddr = ipudata->task.output.width * ipudata->task.output.height
		* fmt_to_bpp(ipudata->task.output.format)/8;

	//allocate ipu memory for output
	ret = ioctl(ipudata->fd, IPU_ALLOC, &ipudata->task.output.paddr);
	if (ret < 0) {
		printf("ioctl ipu_alloc fail\n");
		goto err;
	}

	//Get handle for allocated memory
	ipudata->buf_out = mmap(0, ipudata->sizeo, PROT_READ | PROT_WRITE,
			MAP_SHARED, ipudata->fd, ipudata->task.output.paddr);

	if (!ipudata->buf_out) {
		printf("mmap fail\n");
		goto err;
	}
	printf("Reinit success\n");
	return;
err:
   printf("Reinit error\n");
}

int convert_ipu(struct ipu_data *ipu_data){

	if (ioctl(ipu_data->fd, IPU_QUEUE_TASK, &ipu_data->task) < 0) {
		printf("ioct IPU_QUEUE_TASK fail %x\n", errno);
		return -1;
	}
	
	if (ioctl(ipu_data->fd, IPU_CHECK_TASK, &ipu_data->task) < 0) {
		printf("ioct IPU_CHECK_TASK failed %x\n", errno);
		return -1;
	}
//	printf("IPU_CONV: input=%d,%d,%d | output=%d,%d,%d\n", ipu_data->task.input.width, ipu_data->task.input.height, ipu_data->sizei, ipu_data->task.output.width, ipu_data->task.output.height, ipu_data->sizeo);

	return 0;
}

int release_ipu(struct ipu_data *ipu_data){

	if(ipu_data == NULL) {
		return 0;
	}
	if (ipu_data->buf_out) {
		if(munmap(ipu_data->buf_out, ipu_data->sizeo) < 0){
			printf("Munmap failed %d\n", errno);
		}
	}
	if (ipu_data->buf_in) {
		if(munmap(ipu_data->buf_in, ipu_data->sizei) < 0){
			printf("Munmap failed %d\n", errno);
		}
	}
	if (ipu_data->task.output.paddr && ipu_data->fd > 0) {
		if(ioctl(ipu_data->fd, IPU_FREE, &ipu_data->task.output.paddr) < 0){
			printf("IPU FREE error %d\n", errno);
		}
	}
	if (ipu_data->task.input.paddr && ipu_data->fd > 0){
		if(ioctl(ipu_data->fd, IPU_FREE, &ipu_data->task.input.paddr) < 0){
			printf("IPU FREE error %d\n", errno);
		}
	}
	if(ipu_data->fd > 0) {
		close(ipu_data->fd);
	}
	free(ipu_data);	
	ipu_data = NULL;
	printf( "IPU released\n");
	return 0;
}
