#ifndef ORCA_ICM45686_H
#define ORCA_ICM45686_H

#include <stdint.h>

#define ICM_WHO_AM_I 0xE9

typedef struct {
    int16_t ax, ay, az;
    int16_t gx, gy, gz;
} icm_sample_t;

int icm_init(void);
int icm_read(icm_sample_t *sample);

#endif
