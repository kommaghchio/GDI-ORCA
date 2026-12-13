#include "icm45686.h"
#include "board.h"

#define REG_ACCEL_DATA 0x00
#define REG_PWR_MGMT0  0x10
#define REG_ACCEL_CFG  0x1B
#define REG_GYRO_CFG   0x1C
#define REG_WHO_AM_I   0x72

static uint8_t icm_read_reg(uint8_t reg)
{
    icm_select(1);
    spi1_xfer((uint8_t)(reg | 0x80));
    uint8_t value = spi1_xfer(0);
    icm_select(0);
    return value;
}

static void icm_write_reg(uint8_t reg, uint8_t value)
{
    icm_select(1);
    spi1_xfer(reg);
    spi1_xfer(value);
    while (SPI1->SR & (1u << 7)) {
    }
    icm_select(0);
}

int icm_init(void)
{
    icm_select(0);
    delay_ms(2);
    if (icm_read_reg(REG_WHO_AM_I) != ICM_WHO_AM_I) {
        return 0;
    }
    icm_write_reg(REG_ACCEL_CFG, (uint8_t)((1u << 4) | 8u));
    icm_write_reg(REG_GYRO_CFG, (uint8_t)((1u << 4) | 8u));
    icm_write_reg(REG_PWR_MGMT0, 0x0F);
    delay_ms(1);
    return 1;
}

int icm_read(icm_sample_t *sample)
{
    uint8_t raw[12];
    icm_select(1);
    spi1_xfer((uint8_t)(REG_ACCEL_DATA | 0x80));
    for (int i = 0; i < 12; i++) {
        raw[i] = spi1_xfer(0);
    }
    while (SPI1->SR & (1u << 7)) {
    }
    icm_select(0);

    int16_t *out = &sample->ax;
    for (int i = 0; i < 6; i++) {
        out[i] = (int16_t)((raw[i * 2] << 8) | raw[i * 2 + 1]);
    }
    return 1;
}
