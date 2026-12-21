#ifndef ORCA_BOARD_H
#define ORCA_BOARD_H

#include <stdint.h>

/*
 * STM32F722RET6 pin map from orca.kicad_pcb.
 * The 25 MHz KC2520Z clock is on PH1. PH0 is open, so the core runs from HSI.
 * USB D+/D- are PA11/PA12.
 *
 * PA0  SERVO1   TIM2_CH1     PA4  ICM_CS    GPIO
 * PA1  SERVO2   TIM2_CH2     PA5  ICM_SCK   SPI1
 * PA6  ICM_SDO  SPI1 MISO    PA7  ICM_SDI   SPI1 MOSI
 * PA8  ICM_INT1             PA9  ICM_INT2
 * PB0  ICM_INT2             PB3  SD_CD
 * PB5  BQ_INT               PB6  I2C_SCL
 * PB7  I2C_SDA              PB8  BQ_CE     active low
 * PB9  BMP_INT              PC4  ICM_INT1
 * PC8-PC12 SDMMC1 data and clock. PD2 is open, SD_CMD is not on the MCU.
 * PC14/PC15 LSE 32.768 kHz
 */

#define GPIOA_BASE 0x40020000u
#define GPIOB_BASE 0x40020400u
#define GPIOC_BASE 0x40020800u
#define GPIOD_BASE 0x40020C00u
#define RCC_BASE   0x40023800u
#define PWR_BASE   0x40007000u
#define FLASH_BASE 0x40023C00u
#define SPI1_BASE  0x40013000u
#define TIM2_BASE  0x40000000u

typedef struct {
    volatile uint32_t MODER;
    volatile uint32_t OTYPER;
    volatile uint32_t OSPEEDR;
    volatile uint32_t PUPDR;
    volatile uint32_t IDR;
    volatile uint32_t ODR;
    volatile uint32_t BSRR;
    volatile uint32_t LCKR;
    volatile uint32_t AFR[2];
} GPIO_Type;

typedef struct {
    volatile uint32_t CR;
    volatile uint32_t PLLCFGR;
    volatile uint32_t CFGR;
    volatile uint32_t CIR;
    volatile uint32_t AHB1RSTR;
    volatile uint32_t AHB2RSTR;
    volatile uint32_t AHB3RSTR;
    uint32_t RESERVED0;
    volatile uint32_t APB1RSTR;
    volatile uint32_t APB2RSTR;
    uint32_t RESERVED1;
    uint32_t RESERVED2;
    volatile uint32_t AHB1ENR;
    volatile uint32_t AHB2ENR;
    volatile uint32_t AHB3ENR;
    uint32_t RESERVED3;
    volatile uint32_t APB1ENR;
    volatile uint32_t APB2ENR;
} RCC_Type;

typedef struct {
    volatile uint32_t CR1;
    volatile uint32_t CSR1;
} PWR_Type;

typedef struct {
    volatile uint32_t ACR;
} FLASH_Type;

typedef struct {
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t SR;
    volatile uint32_t DR;
} SPI_Type;

typedef struct {
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t SMCR;
    volatile uint32_t DIER;
    volatile uint32_t SR;
    volatile uint32_t EGR;
    volatile uint32_t CCMR1;
    volatile uint32_t CCMR2;
    volatile uint32_t CCER;
    volatile uint32_t CNT;
    volatile uint32_t PSC;
    volatile uint32_t ARR;
    uint32_t RESERVED;
    volatile uint32_t CCR1;
    volatile uint32_t CCR2;
} TIM_Type;

#define GPIOA ((GPIO_Type *)GPIOA_BASE)
#define GPIOB ((GPIO_Type *)GPIOB_BASE)
#define GPIOC ((GPIO_Type *)GPIOC_BASE)
#define GPIOD ((GPIO_Type *)GPIOD_BASE)
#define RCC   ((RCC_Type *)RCC_BASE)
#define PWR   ((PWR_Type *)PWR_BASE)
#define FLASH ((FLASH_Type *)FLASH_BASE)
#define SPI1  ((SPI_Type *)SPI1_BASE)
#define TIM2  ((TIM_Type *)TIM2_BASE)

#define PIN_ICM_CS   4
#define PIN_SERVO1   0
#define PIN_SERVO2   1
#define PIN_I2C_SCL  6
#define PIN_I2C_SDA  7
#define PIN_BQ_CE    8
#define PIN_SD_CD    3
#define PIN_BMP_INT  9
#define PIN_BQ_INT   5
#define PIN_ICM_INT1 4
#define PIN_ICM_INT2 0

extern uint32_t SystemCoreClock;

void clock_init(void);
void delay_init(void);
void delay_us(uint32_t us);
void delay_ms(uint32_t ms);

void gpio_clocks(void);
void gpio_out(GPIO_Type *port, int pin, int open_drain);
void gpio_in(GPIO_Type *port, int pin, int pull);
void gpio_af(GPIO_Type *port, int pin, int af);
void gpio_write(GPIO_Type *port, int pin, int high);
int gpio_read(GPIO_Type *port, int pin);

void spi1_init(void);
uint8_t spi1_xfer(uint8_t out);
void icm_select(int selected);

int i2c_write(uint8_t addr, uint8_t reg, const uint8_t *data, int len);
int i2c_read(uint8_t addr, uint8_t reg, uint8_t *data, int len);

#endif
