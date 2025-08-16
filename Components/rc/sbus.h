#pragma once

#include <stdint.h>
#include <stdbool.h>

///////////////////////////////////////SBUS CHANNELS///////////////////////////////////////
#define DEBUG_SBUS_FRAME_INTERVAL 3
#define SBUS_FLAG_CHANNEL_17        (1 << 0)
#define SBUS_FLAG_CHANNEL_18        (1 << 1)
#define SBUS_MAX_CHANNEL 18
#define SBUS_FLAG_SIGNAL_LOSS       (1 << 2)
#define SBUS_FLAG_FAILSAFE_ACTIVE   (1 << 3)
// SBUS 通道数据结构
typedef struct sbusChannels_s {
    // 176 bits of data (11 bits per channel * 16 channels) = 22 bytes.
    unsigned int chan0 : 11;
    unsigned int chan1 : 11;
    unsigned int chan2 : 11;
    unsigned int chan3 : 11;
    unsigned int chan4 : 11;
    unsigned int chan5 : 11;
    unsigned int chan6 : 11;
    unsigned int chan7 : 11;
    unsigned int chan8 : 11;
    unsigned int chan9 : 11;
    unsigned int chan10 : 11;
    unsigned int chan11 : 11;
    unsigned int chan12 : 11;
    unsigned int chan13 : 11;
    unsigned int chan14 : 11;
    unsigned int chan15 : 11;
    uint8_t flags;
} __attribute__((__packed__)) sbusChannels_t;
// SBUS通道数据结构大小
#define SBUS_CHANNEL_DATA_LENGTH sizeof(sbusChannels_t)
///////////////////////////////////////SBUS CHANNELS///////////////////////////////////////

#define SBUS_BAUDRATE                 100000
#define SBUS_RX_REFRESH_RATE          11000
#define SBUS_TIME_NEEDED_PER_FRAME    3000
#define SBUS_FAST_BAUDRATE              200000
#define SBUS_FAST_RX_REFRESH_RATE       6000
#define SBUS_STATE_FAILSAFE (1 << 0)
#define SBUS_STATE_SIGNALLOSS (1 << 1)
#define SBUS_FRAME_SIZE (SBUS_CHANNEL_DATA_LENGTH + 2) // SBUS帧长度(固定)
#define SBUS_FRAME_BEGIN_BYTE 0x0F
#define SBUS_DIGITAL_CHANNEL_MIN 173
#define SBUS_DIGITAL_CHANNEL_MAX 1812

// 串口配置
// #define SBUS_PORT_OPTIONS (SERIAL_STOPBITS_2 | SERIAL_PARITY_EVEN)

// SBUS 帧格式
struct sbusFrame_s {
    uint8_t syncByte; // 帧头固定为0x0F
    sbusChannels_t channels; // 16通道数据
    /**
     * The endByte is 0x00 on FrSky and some futaba RX's, on Some SBUS2 RX's the value indicates the telemetry byte that is sent after every 4th sbus frame.
     *
     * See https://github.com/cleanflight/cleanflight/issues/590#issuecomment-101027349
     * and
     * https://github.com/cleanflight/cleanflight/issues/590#issuecomment-101706023
     */
    uint8_t endByte;
} __attribute__ ((__packed__));

// SBUS 帧联合
typedef union sbusFrame_u {
    uint8_t bytes[SBUS_FRAME_SIZE]; // 帧数据缓冲区
    struct sbusFrame_s frame; // 帧数据结构(解析使用)
} sbusFrame_t;

// SBUS 解析器数据结构
typedef struct sbusFrameData_s {
    sbusFrame_t frame;  // 帧联合
    uint32_t startAtUs; // 帧接收开始时间(us)
    uint8_t position;   // 缓冲区指针位置
    bool done;          // 帧接收完毕标志
} sbusFrameData_t;

typedef enum {
    RX_FRAME_PENDING = 0,
    RX_FRAME_COMPLETE = (1 << 0),
    RX_FRAME_FAILSAFE = (1 << 1),
    RX_FRAME_PROCESSING_REQUIRED = (1 << 2),
    RX_FRAME_DROPPED = (1 << 3)
} rxFrameState_e;
