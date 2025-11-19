
#ifndef _VPU_H
#define _VPU_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <imxvpuapi/imxvpuapi.h>


struct Context* init_vpu(unsigned int width, unsigned int height, unsigned char *input_file, unsigned char *output_file);

//void* acquire_output_buffer(void *context, size_t size, void **acquired_handle);

//void finish_output_buffer(void *context, void *acquired_handle);

int convert_vpu(struct Context *ctx, unsigned int total, unsigned int *out_size);

void release_vpu(struct Context *ctx);

struct Context_JPEG* init_vpu_jpeg(unsigned int width, unsigned int height, unsigned int quality);

void reinit_vpu(struct Context_JPEG **ctx, unsigned int width, unsigned int height, unsigned int quality);

int convert_jpeg(struct Context_JPEG *ctx, uint8_t *, uint8_t*, unsigned int*);

void shutdown_vpu_jpeg(struct Context_JPEG *ctx);

#endif
