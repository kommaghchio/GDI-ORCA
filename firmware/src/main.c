#include "board.h"
#include "bmp580.h"
#include "icm45686.h"
#include "servo.h"

volatile int g_imu_ok;
volatile int g_baro_ok;
volatile int g_sd_present;
volatile int32_t g_temp_mC;
volatile int32_t g_pressure_Pa;
volatile int16_t g_accel_mg[3];

static int pulse_from_mg(int mg)
{
    int pulse = 1500 + (mg / 5);
    if (pulse < 1000) {
        pulse = 1000;
    }
    if (pulse > 2000) {
        pulse = 2000;
    }
    return pulse;
}

int main(void)
{
    clock_init();
    delay_init();
    gpio_clocks();
    spi1_init();
    servo_init();

    gpio_out(GPIOB, PIN_BQ_CE, 0);
    gpio_write(GPIOB, PIN_BQ_CE, 0);
    gpio_in(GPIOC, PIN_ICM_INT1, 1);
    gpio_in(GPIOA, 8, 1);
    gpio_in(GPIOB, PIN_ICM_INT2, 1);
    gpio_in(GPIOA, 9, 1);
    gpio_in(GPIOB, PIN_BQ_INT, 1);
    gpio_in(GPIOB, PIN_BMP_INT, 1);
    gpio_in(GPIOB, PIN_SD_CD, 1);

    g_imu_ok = icm_init();
    g_baro_ok = bmp_init();

    uint32_t tick = 0;
    for (;;) {
        g_sd_present = gpio_read(GPIOB, PIN_SD_CD) == 0;
        if (g_imu_ok) {
            icm_sample_t sample;
            icm_read(&sample);
            g_accel_mg[0] = (int16_t)((sample.ax * 1000) / 2048);
            g_accel_mg[1] = (int16_t)((sample.ay * 1000) / 2048);
            g_accel_mg[2] = (int16_t)((sample.az * 1000) / 2048);
            servo_set_us(1, pulse_from_mg(g_accel_mg[0]));
            servo_set_us(2, pulse_from_mg(g_accel_mg[1]));
        }
        if (g_baro_ok && (tick % 40u) == 0u) {
            bmp_sample_t air;
            if (bmp_read(&air)) {
                g_temp_mC = air.temp_mC;
                g_pressure_Pa = air.press_Pa;
            }
        }
        delay_ms(5);
        tick++;
    }
}
