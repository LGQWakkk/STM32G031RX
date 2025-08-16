// 20250804 Wakkk
#include "system.h"
#include "si24r1.h"
#include "usart.h"

#define G031_MODE_RX

#define LOG_UART_HANDLE huart2
uint8_t log_buffer[128];
static uint8_t si24r1_rx_buffer[33];

/////////////////////////////////////////////////////////////////////////////////////////////
#ifdef G031_MODE_TX
uint8_t uart_byte_buffer[1]; // 单字节接收缓冲区
uint8_t uart_buffer[32]; // 接收缓冲区
uint8_t frame_buffer[32]; // 帧缓冲区
bool has_received_frame = false;
uint8_t uart_buffer_len = 0;
uint8_t uart_buffer_checksum = 0;
bool has_detected_frame_head = false;

// UART 接收复位
void uart_buffer_reset(void)
{
    has_detected_frame_head = false;
    uart_buffer_len = 0;
    uart_buffer_checksum = 0;
}

// UART 接收回调函数
void uart_rx_callback(uint8_t data)
{
    if(data == 0xAA){
        has_detected_frame_head = true;
        return;
    }
    if(has_detected_frame_head){
        uart_buffer[uart_buffer_len] = data;
        uart_buffer_len++;
        if(uart_buffer_len >= 32){
            uint8_t check_sum = 0;
            for(uint8_t i=0; i<31; i++){
                check_sum += uart_buffer[i];
            }
            if(check_sum == uart_buffer[31]){
                for(uint8_t i=0; i<32; i++){
                    frame_buffer[i] = uart_buffer[i]; // Copy
                }
                has_received_frame = true;
            }
            uart_buffer_reset();
        }
    }
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if(huart == &LOG_UART_HANDLE){
        uart_rx_callback(uart_byte_buffer[0]);
        HAL_UART_Receive_IT(&LOG_UART_HANDLE, uart_byte_buffer, 1);
    }
}

#endif
/////////////////////////////////////////////////////////////////////////////////////////////

void slog(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    vsnprintf((char*)log_buffer, sizeof(log_buffer), fmt, args);
    va_end(args);
    HAL_UART_Transmit(&LOG_UART_HANDLE, (uint8_t*)log_buffer, strlen((char*)log_buffer), 1000);
}

void system_init(void)
{
    HAL_Delay(1000);
    slog("System Init\r\n");
    slog("SI24R1 Init\r\n");
#ifdef G031_MODE_TX
    si24r1_init(MODE_TX);
    slog("UART RX Start\r\n");
    HAL_UART_Receive_IT(&LOG_UART_HANDLE, uart_byte_buffer, 1);
#else
    si24r1_init(MODE_RX);
    uint8_t status = si24r1_read_reg(STATUS);
    si24r1_write_reg(STATUS, status); // 清除中断
#endif
}

void system_loop(void)
{
#ifdef G031_MODE_TX
    if(has_received_frame){
        has_received_frame = false;
        // 转发至SI24R1 TX
        si24r1_fast_tx(frame_buffer);
        slog("SI24R1 Send Frame Success\r\n");
    }
#else
    while(SI24R1_GET_IRQ_PIN());
    uint8_t len = si24r1_check_rx(&(si24r1_rx_buffer[1]));
    if(len == 32){
        si24r1_rx_buffer[0] = 0xAA;
        HAL_UART_Transmit(&LOG_UART_HANDLE, si24r1_rx_buffer, 33, 1000); // 转发到UART
    }
#endif
}
