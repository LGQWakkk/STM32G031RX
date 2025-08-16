#pragma once

// 可拓展GPIO: 
// GPIO1-PB8
// GPIO2-PC14
// GPIO3-PC15
// 其中LED连接到GPIO2和GPIO3

// PWM通道输出
// PWM1-PA0-TIM2-CH1
// PWM2-PB3-TIM2-CH2
// PWM3-PC6-TIM2-CH3
// PWM4-PA3-TIM2-CH4
// PWM5-PB4-TIM3-CH1
// PWM6-PB5-TIM3-CH2
// PWM7-PB0-TIM3-CH3
// PWM8-PB1-TIM3-CH4

// ADC通道输入
// ADC1-PA5
// ADC2-PA6

// UART通信接口
// UART1 UART2

#include "main.h"
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stddef.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include "usart.h"

void slog(const char *fmt, ...);
void system_init(void);
void system_loop(void);
void uart_buffer_reset(void);
void uart_rx_callback(uint8_t data);
