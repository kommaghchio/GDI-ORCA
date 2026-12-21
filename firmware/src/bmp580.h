#ifndef ORCA_BMP580_H
#define ORCA_BMP580_H

#include <stdint.h>

#define BMP580_ADDR    0x46
#define BMP580_ADDR_ALT 0x47
#define BMP580_CHIP_ID 0x50

typedef struct {
    int32_t temp_mC;
    int32_t press_Pa;
} bmp_sample_t;

int bmp_init(void);
int bmp_read(bmp_sample_t *sample);

#endif
