/* example for how to use the imxvpuapi encoder interface to encode JPEGs
 * Copyright (C) 2014 Carlos Rafael Giani
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301
 * USA
 */


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "imxvpuapi/imxvpuapi_jpeg.h"

#include "vpu_.h"

/* This is a simple example of how to encode JPEGs with the imxvpuapi library.
 * It reads the given raw YUV file and configures the VPU to encode MJPEG data.
 * Then, the encoded JPEG data is written to the output file.
 *
 * This example expects as input a file with uncompressed 320x240 i420 frames.
 *
 * Note that using the JPEG encoder is optional, and it is perfectly OK to use
 * the lower-level video encoder API for JPEGs as well. (In fact, this is what
 * the JPEG encoder does internally.) The JPEG encoder is considerably easier
 * to use and requires less boilerplate code, however. */


#define COLOR_FORMAT IMX_VPU_COLOR_FORMAT_YUV420


struct Context_JPEG
{
	unsigned char *fin, *fout;
	unsigned int y_stride, cbcr_stride, y_size, cbcr_size, total_size;
	unsigned int width, height;
	ImxVpuJPEGEncoder *jpeg_encoder;
	ImxVpuFramebuffer framebuffer;
	uint8_t *mapped_virtual_address;
	ImxVpuJPEGEncParams enc_params;
};

void logging_fn(ImxVpuLogLevel level, char const *file, int const line, char const *fn, const char *format, ...)
{
  va_list args;

  char const *lvlstr = "";
  switch (level)
  {
    case IMX_VPU_LOG_LEVEL_ERROR: lvlstr = "ERROR"; break;
    case IMX_VPU_LOG_LEVEL_WARNING: lvlstr = "WARNING"; break;
    case IMX_VPU_LOG_LEVEL_INFO: lvlstr = "info"; break;
    case IMX_VPU_LOG_LEVEL_DEBUG: lvlstr = "debug"; break;
    case IMX_VPU_LOG_LEVEL_TRACE: lvlstr = "trace"; break;
    case IMX_VPU_LOG_LEVEL_LOG: lvlstr = "log"; break;
    default: break;
  }

  fprintf(stderr, "%s:%d (%s)   %s: ", file, line, fn, lvlstr);

  va_start(args, format);
  vfprintf(stderr, format, args);
  va_end(args);

  fprintf(stderr, "\n");
}

void* acquire_output_buffer_jpeg(void *context, size_t size, void **acquired_handle)
{
	void *mem;

	((void)(context));

	/* In this example, "acquire" a buffer by simply allocating it with malloc() */
	mem = malloc(size);
	*acquired_handle = mem;
//	fprintf(stderr, "acquired output buffer, handle %p\n", *acquired_handle);
	return mem;
}

void finish_output_buffer_jpeg(void *context, void *acquired_handle)
{
	((void)(context));

	/* Nothing needs to be done here in this example. Just log this call. */
//	fprintf(stderr, "finished output buffer, handle %p\n", acquired_handle);
}

struct Context_JPEG* init_vpu_jpeg(unsigned int width, unsigned int height, unsigned int quality)
{
  struct Context_JPEG *ctx;

  ctx = calloc(1, sizeof(struct Context_JPEG));

  ctx->width = width;
  ctx->height = height;
  quality = quality > 80 ? 80 : quality;

  //YUV444
  ctx->y_stride = width;
  ctx->cbcr_stride = width;
  ctx->y_size = width * height;
  ctx->cbcr_size = width * height;
  ctx->total_size = ctx->y_size + (ctx->cbcr_size * 2);


  //imx_vpu_set_logging_threshold(IMX_VPU_LOG_LEVEL_TRACE);
  //imx_vpu_set_logging_function(logging_fn);
  /* Open the JPEG encoder */
  imx_vpu_jpeg_enc_open(&(ctx->jpeg_encoder), NULL);


  /* Set up the encoding parameters */

  memset(&ctx->enc_params, 0, sizeof(ctx->enc_params));
  ctx->enc_params.frame_width = ctx->width;
  ctx->enc_params.frame_height = ctx->height;
  ctx->enc_params.quality_factor = quality;
  ctx->enc_params.color_format = IMX_VPU_COLOR_FORMAT_YUV444;
  ctx->enc_params.acquire_output_buffer = acquire_output_buffer_jpeg;
  ctx->enc_params.finish_output_buffer = finish_output_buffer_jpeg;
  ctx->enc_params.output_buffer_context = NULL;

  memset(&ctx->framebuffer, 0, sizeof(ctx->framebuffer));
  /* Initialize the input framebuffer */
  ctx->framebuffer.y_stride = ctx->y_stride;
  ctx->framebuffer.cbcr_stride = ctx->cbcr_stride;
  ctx->framebuffer.y_offset = 0;
  ctx->framebuffer.cb_offset = ctx->y_size;
  ctx->framebuffer.cr_offset = ctx->y_size + ctx->cbcr_size;
  /* Allocate a DMA buffer for the input pixels. In production,
   * it is typically more efficient to make sure the input frames
   * already come in DMA / physically contiguous memory, so the
   * encoder can read from them directly. */
  /* Load the input pixels into the DMA buffer */
  ctx->framebuffer.dma_buffer = imx_vpu_dma_buffer_allocate(imx_vpu_enc_get_default_allocator(), ctx->total_size, 1, 0);
  if (ctx->framebuffer.dma_buffer == NULL)
  {
    fprintf(stderr, "could not allocate DMA buffer for input framebuffer\n");
    return NULL;
  }

  ctx->mapped_virtual_address = imx_vpu_dma_buffer_map(ctx->framebuffer.dma_buffer, IMX_VPU_MAPPING_FLAG_WRITE);

  printf("VPU ######## \nconfigs=%d,%d,%d\n", ctx->enc_params.frame_width, ctx->enc_params.frame_height, ctx->total_size);
  return ctx;
}

void reinit_vpu(struct Context_JPEG **ctx, unsigned int width, unsigned int height, unsigned int quality){
	shutdown_vpu_jpeg(*ctx);
	*ctx = init_vpu_jpeg(width, height, quality);
}

int convert_jpeg(struct Context_JPEG *ctx, uint8_t *ip_buf, uint8_t *op_buf, unsigned int *outsize)
{
	ImxVpuEncReturnCodes enc_ret;
	void *acquired_handle;
	size_t output_buffer_size;

	ctx->fin = ip_buf;
	ctx->fout = op_buf;

	memcpy(ctx->mapped_virtual_address, ctx->fin, ctx->total_size);

	/* Do the actual encoding */
	enc_ret = imx_vpu_jpeg_enc_encode(ctx->jpeg_encoder, &ctx->framebuffer, &ctx->enc_params, &acquired_handle, &output_buffer_size);

	if (enc_ret != IMX_VPU_ENC_RETURN_CODE_OK)
	{
		fprintf(stderr, "could not encode this image : %s\n", imx_vpu_enc_error_string(enc_ret));
		goto finish;
	}


	/* Write out the encoded frame to the output file. The encoder
	 * will have called acquire_output_buffer(), which acquires a
	 * buffer by malloc'ing it. The "handle" in this example is
	 * just the pointer to the allocated memory. This means that
	 * here, acquired_handle is the pointer to the encoded frame
	 * data. Write it to file. In production, the acquire function
	 * could retrieve an output memory block from a buffer pool for
	 * example. */
	memcpy(ctx->fout, acquired_handle, output_buffer_size);
	*outsize = output_buffer_size;

//  printf("VPU_CONV: width=%d, height=%d, size=%d\n", ctx->width, ctx->height, ctx->total_size);

finish:
	if (acquired_handle != NULL)
		free(acquired_handle);

	return 0;
}

void shutdown_vpu_jpeg(struct Context_JPEG *ctx)
{
	if(ctx == NULL) return;
	//unmap buffer
	imx_vpu_dma_buffer_unmap(ctx->framebuffer.dma_buffer);
	/* The framebuffer's DMA buffer isn't needed anymore, since we just
	 * did the encoding, so deallocate it */
	imx_vpu_dma_buffer_deallocate(ctx->framebuffer.dma_buffer);
	/* Shut down the JPEG encoder */
	imx_vpu_jpeg_enc_close(ctx->jpeg_encoder);

	free(ctx);
	printf("VPU released\n");
}
