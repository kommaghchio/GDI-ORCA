#include "board.h"

uint32_t SystemCoreClock = 16000000u;

#define DWT_CTRL   (*(volatile uint32_t *)0xE0001000u)
#define DWT_CYCCNT (*(volatile uint32_t *)0xE0001004u)
#define DEMCR      (*(volatile uint32_t *)0xE000EDFCu)

void clock_init(void)
{
    RCC->CR |= (1u << 18);
    RCC->CR |= (1u << 16);
    for (uint32_t n = 0; n < 1000000u; n++) {
        if (RCC->CR & (1u << 17)) {
            break;
        }
        if (n == 999999u) {
            RCC->CR &= ~((1u << 16) | (1u << 18));
            SystemCoreClock = 16000000u;
            FLASH->ACR = 0;
            return;
        }
    }

    RCC->APB1ENR |= (1u << 28);
    PWR->CR1 = (PWR->CR1 & ~(3u << 14)) | (3u << 14);
    PWR->CR1 |= (1u << 16);
    for (uint32_t n = 0; n < 1000000u && (PWR->CSR1 & (1u << 16)) == 0; n++) {
    }
    PWR->CR1 |= (1u << 17);
    for (uint32_t n = 0; n < 1000000u && (PWR->CSR1 & (1u << 17)) == 0; n++) {
    }

    RCC->PLLCFGR = 25u | (432u << 6) | (1u << 22) | (9u << 24);
    RCC->CR |= (1u << 24);
    while ((RCC->CR & (1u << 25)) == 0) {
    }

    FLASH->ACR = 7u | (1u << 8) | (1u << 9);
    RCC->CFGR = (5u << 10) | (4u << 13);
    RCC->CFGR = (RCC->CFGR & ~3u) | 2u;
    while ((RCC->CFGR & (3u << 2)) != (2u << 2)) {
    }
    SystemCoreClock = 216000000u;
}

void delay_init(void)
{
    DEMCR |= (1u << 24);
    DWT_CYCCNT = 0;
    DWT_CTRL |= 1u;
}

void delay_us(uint32_t us)
{
    uint32_t start = DWT_CYCCNT;
    uint32_t ticks = us * (SystemCoreClock / 1000000u);
    while ((DWT_CYCCNT - start) < ticks) {
    }
}

void delay_ms(uint32_t ms)
{
    while (ms--) {
        delay_us(1000);
    }
}

void gpio_clocks(void)
{
    RCC->AHB1ENR |= (1u << 0) | (1u << 1) | (1u << 2) | (1u << 3);
}

void gpio_out(GPIO_Type *port, int pin, int open_drain)
{
    port->MODER = (port->MODER & ~(3u << (pin * 2))) | (1u << (pin * 2));
    if (open_drain) {
        port->OTYPER |= (1u << pin);
    } else {
        port->OTYPER &= ~(1u << pin);
    }
    port->OSPEEDR |= (3u << (pin * 2));
    port->PUPDR &= ~(3u << (pin * 2));
}

void gpio_in(GPIO_Type *port, int pin, int pull)
{
    port->MODER &= ~(3u << (pin * 2));
    port->PUPDR = (port->PUPDR & ~(3u << (pin * 2))) | ((uint32_t)pull << (pin * 2));
}

void gpio_af(GPIO_Type *port, int pin, int af)
{
    port->MODER = (port->MODER & ~(3u << (pin * 2))) | (2u << (pin * 2));
    port->OSPEEDR |= (3u << (pin * 2));
    port->OTYPER &= ~(1u << pin);
    int idx = pin >> 3;
    int shift = (pin & 7) * 4;
    port->AFR[idx] = (port->AFR[idx] & ~(0xFu << shift)) | ((uint32_t)af << shift);
}

void gpio_write(GPIO_Type *port, int pin, int high)
{
    port->BSRR = high ? (1u << pin) : (1u << (pin + 16));
}

int gpio_read(GPIO_Type *port, int pin)
{
    return (int)((port->IDR >> pin) & 1u);
}

void spi1_init(void)
{
    RCC->APB2ENR |= (1u << 12);
    gpio_af(GPIOA, 5, 5);
    gpio_af(GPIOA, 6, 5);
    gpio_af(GPIOA, 7, 5);
    gpio_out(GPIOA, PIN_ICM_CS, 0);
    gpio_write(GPIOA, PIN_ICM_CS, 1);

    SPI1->CR1 = (1u << 0) | (1u << 1) | (1u << 2) | (3u << 3) | (1u << 8) | (1u << 9);
    SPI1->CR2 = (7u << 8) | (1u << 12);
    SPI1->CR1 |= (1u << 6);
}

uint8_t spi1_xfer(uint8_t out)
{
    while ((SPI1->SR & (1u << 1)) == 0) {
    }
    *(volatile uint8_t *)&SPI1->DR = out;
    while ((SPI1->SR & 1u) == 0) {
    }
    return *(volatile uint8_t *)&SPI1->DR;
}

void icm_select(int selected)
{
    gpio_write(GPIOA, PIN_ICM_CS, selected ? 0 : 1);
}

static void i2c_pins(void)
{
    gpio_out(GPIOB, PIN_I2C_SCL, 1);
    gpio_out(GPIOB, PIN_I2C_SDA, 1);
    gpio_write(GPIOB, PIN_I2C_SCL, 1);
    gpio_write(GPIOB, PIN_I2C_SDA, 1);
}

static int scl_release(void)
{
    gpio_write(GPIOB, PIN_I2C_SCL, 1);
    for (int n = 0; n < 200; n++) {
        if (gpio_read(GPIOB, PIN_I2C_SCL)) {
            return 1;
        }
        delay_us(5);
    }
    return 0;
}

static void i2c_start(void)
{
    gpio_write(GPIOB, PIN_I2C_SDA, 1);
    scl_release();
    delay_us(5);
    gpio_write(GPIOB, PIN_I2C_SDA, 0);
    delay_us(5);
    gpio_write(GPIOB, PIN_I2C_SCL, 0);
}

static void i2c_stop(void)
{
    gpio_write(GPIOB, PIN_I2C_SDA, 0);
    delay_us(5);
    scl_release();
    delay_us(5);
    gpio_write(GPIOB, PIN_I2C_SDA, 1);
    delay_us(5);
}

static int i2c_write_byte(uint8_t byte)
{
    for (int bit = 7; bit >= 0; bit--) {
        gpio_write(GPIOB, PIN_I2C_SDA, (byte >> bit) & 1);
        delay_us(4);
        if (!scl_release()) {
            return 0;
        }
        delay_us(4);
        gpio_write(GPIOB, PIN_I2C_SCL, 0);
    }
    gpio_write(GPIOB, PIN_I2C_SDA, 1);
    delay_us(4);
    if (!scl_release()) {
        return 0;
    }
    delay_us(4);
    int ack = gpio_read(GPIOB, PIN_I2C_SDA) == 0;
    gpio_write(GPIOB, PIN_I2C_SCL, 0);
    return ack;
}

static uint8_t i2c_read_byte(int ack)
{
    uint8_t byte = 0;
    gpio_write(GPIOB, PIN_I2C_SDA, 1);
    for (int bit = 7; bit >= 0; bit--) {
        delay_us(4);
        scl_release();
        delay_us(4);
        byte = (uint8_t)((byte << 1) | (gpio_read(GPIOB, PIN_I2C_SDA) & 1));
        gpio_write(GPIOB, PIN_I2C_SCL, 0);
    }
    gpio_write(GPIOB, PIN_I2C_SDA, ack ? 0 : 1);
    delay_us(4);
    scl_release();
    delay_us(4);
    gpio_write(GPIOB, PIN_I2C_SCL, 0);
    gpio_write(GPIOB, PIN_I2C_SDA, 1);
    return byte;
}

static int i2c_ready;

static void i2c_begin(void)
{
    if (!i2c_ready) {
        i2c_pins();
        i2c_ready = 1;
        delay_us(10);
    }
}

int i2c_write(uint8_t addr, uint8_t reg, const uint8_t *data, int len)
{
    i2c_begin();
    i2c_start();
    int ok = i2c_write_byte((uint8_t)(addr << 1));
    ok = ok && i2c_write_byte(reg);
    for (int i = 0; i < len; i++) {
        ok = ok && i2c_write_byte(data[i]);
    }
    i2c_stop();
    return ok;
}

int i2c_read(uint8_t addr, uint8_t reg, uint8_t *data, int len)
{
    i2c_begin();
    i2c_start();
    int ok = i2c_write_byte((uint8_t)(addr << 1));
    ok = ok && i2c_write_byte(reg);
    i2c_start();
    ok = ok && i2c_write_byte((uint8_t)((addr << 1) | 1));
    for (int i = 0; i < len; i++) {
        data[i] = i2c_read_byte(i + 1 < len);
    }
    i2c_stop();
    return ok;
}
