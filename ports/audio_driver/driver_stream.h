#ifndef AWDS_DRIVER_STREAM_H
#define AWDS_DRIVER_STREAM_H
#include <stdint.h>
/* Only the verified AWRE stereo ADPCM STRM format. No full decoded cache. */
int awds_stream_validate(const uint8_t *data,uint32_t size);
int awds_stream_start(const uint8_t *data,uint32_t size,unsigned volume);
void awds_stream_stop(void);
void awds_stream_gain(unsigned gain);
int awds_stream_active(void);
void awds_stream_sample(int16_t out[2]);
#endif
