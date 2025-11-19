
#include <stdio.h>
#include <stdint.h>
#include <bayer2rgb/bayer2rgb.h>


static struct image_in img_in;
static struct image_out img_out;

#define BPP_TO_BYTE(_bpp)	(((_bpp) + 7) / 8)

int init_bayer2rgb(unsigned int width, unsigned int height){

	img_in = (struct image_in) {
		//.type   = BAYER_GRBG,
		.type   = BAYER_BGGR,
		.info	= {
			.bpp		= 8,
			.w		= width,
			.h		= height,
			.stride		= width * BPP_TO_BYTE(8),
			.total_size	= width * height * BPP_TO_BYTE(8),
		},
	};

	img_out = (struct image_out) {
		.quality = 0 | (1u << QUALITY_ROUND_4),
		.type = RGB_FMT_RGBx,
		.info	= {
			.bpp		= 32,
			.w		= width,
			.h		= height,
			.stride		= width * BPP_TO_BYTE(32),
			.total_size	= width * height * BPP_TO_BYTE(32),
		},
	};

	return 0;
}

int convert_bayer2rgb(const uint8_t *data_in, uint8_t *data_out){

	img_in.data = data_in;
	img_in.info.memory = data_in;

	img_out.data = data_out;
	img_out.info.memory = data_out;
	bayer2rgb_convert_neon(&img_in, &img_out, NULL);

	return 0;
}
