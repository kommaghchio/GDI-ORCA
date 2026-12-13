#include "servo.h"
#include "board.h"

void servo_init(void)
{
    RCC->APB1ENR |= 1u;
    gpio_af(GPIOA, PIN_SERVO1, 1);
    gpio_af(GPIOA, PIN_SERVO2, 1);

    uint32_t timclk = SystemCoreClock;
    if (SystemCoreClock > 16000000u) {
        timclk = SystemCoreClock / 2u;
    }
    TIM2->PSC = (timclk / 1000000u) - 1u;
    TIM2->ARR = 20000u - 1u;
    TIM2->CCR1 = 1500u;
    TIM2->CCR2 = 1500u;
    TIM2->CCMR1 = (6u << 4) | (1u << 3) | (6u << 12) | (1u << 11);
    TIM2->CCER = (1u << 0) | (1u << 4);
    TIM2->EGR = 1u;
    TIM2->CR1 = (1u << 7) | 1u;
}

void servo_set_us(int channel, int pulse_us)
{
    if (pulse_us < 1000) {
        pulse_us = 1000;
    }
    if (pulse_us > 2000) {
        pulse_us = 2000;
    }
    if (channel == 1) {
        TIM2->CCR1 = (uint32_t)pulse_us;
    } else if (channel == 2) {
        TIM2->CCR2 = (uint32_t)pulse_us;
    }
}
