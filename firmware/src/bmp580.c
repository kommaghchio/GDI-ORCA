#include "bmp580.h"
#include "board.h"

#define REG_CHIP_ID    0x01
#define REG_TEMP_XLSB  0x1D
#define REG_OSR        0x36
#define REG_ODR        0x37
#define REG_CMD        0x7E

static int32_t unpack24(const uint8_t *p)
{
    int32_t value = ((int32_t)p[2] << 16) | ((int32_t)p[1] << 8) | p[0];
    if (value & 0x800000) {
        value |= ~0xFFFFFF;
    }
    return value;
}

static uint8_t bmp_addr = BMP580_ADDR;

static int bmp_probe(uint8_t addr)
{
    uint8_t cmd = 0xB6;
    uint8_t id = 0;
    if (!i2c_write(addr, REG_CMD, &cmd, 1)) {
        return 0;
    }
    delay_ms(3);
    if (!i2c_read(addr, REG_CHIP_ID, &id, 1) || id != BMP580_CHIP_ID) {
        return 0;
    }
    bmp_addr = addr;
    return 1;
}

int bmp_init(void)
{
    if (!bmp_probe(BMP580_ADDR) && !bmp_probe(BMP580_ADDR_ALT)) {
        return 0;
    }
    uint8_t odr = (uint8_t)(0x80u | (0x0Fu << 2));
    uint8_t osr = 0x40;
    if (!i2c_write(bmp_addr, REG_ODR, &odr, 1)) {
        return 0;
    }
    if (!i2c_write(bmp_addr, REG_OSR, &osr, 1)) {
        return 0;
    }
    odr = (uint8_t)(odr | 0x01);
    return i2c_write(bmp_addr, REG_ODR, &odr, 1);
}

int bmp_read(bmp_sample_t *sample)
{
    uint8_t raw[6];
    if (!i2c_read(bmp_addr, REG_TEMP_XLSB, raw, 6)) {
        return 0;
    }
    int32_t temp = unpack24(&raw[0]);
    int32_t press = unpack24(&raw[3]);
    sample->temp_mC = (temp * 1000) / 65536;
    sample->press_Pa = press / 64;
    return 1;
}
