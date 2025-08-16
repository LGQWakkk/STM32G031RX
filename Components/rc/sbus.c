// 20250717 Wakkk for hal ll
// from betaflight
#include "sbus.h"

static uint16_t sbusChannelData[SBUS_MAX_CHANNEL];// 解析后通道数据
static sbusFrameData_t sbusFrameData;// SBUS解析器结构

/*
 * Observations
 *
 * FrSky X8R
 * time between frames: 6ms.
 * time to send frame: 3ms.
*
 * Futaba R6208SB/R6303SB
 * time between frames: 11ms.
 * time to send frame: 3ms.
 */

///////////////////////////////////////SBUS CHANNELS///////////////////////////////////////

// 解析器提取通道数据
uint8_t sbusChannelsDecode(const sbusChannels_t *channels)
{
    sbusChannelData[0] = channels->chan0;
    sbusChannelData[1] = channels->chan1;
    sbusChannelData[2] = channels->chan2;
    sbusChannelData[3] = channels->chan3;
    sbusChannelData[4] = channels->chan4;
    sbusChannelData[5] = channels->chan5;
    sbusChannelData[6] = channels->chan6;
    sbusChannelData[7] = channels->chan7;
    sbusChannelData[8] = channels->chan8;
    sbusChannelData[9] = channels->chan9;
    sbusChannelData[10] = channels->chan10;
    sbusChannelData[11] = channels->chan11;
    sbusChannelData[12] = channels->chan12;
    sbusChannelData[13] = channels->chan13;
    sbusChannelData[14] = channels->chan14;
    sbusChannelData[15] = channels->chan15;
    // 数字通道处理
    if (channels->flags & SBUS_FLAG_CHANNEL_17){
        sbusChannelData[16] = SBUS_DIGITAL_CHANNEL_MAX;
    }else{
        sbusChannelData[16] = SBUS_DIGITAL_CHANNEL_MIN;
    }
    if (channels->flags & SBUS_FLAG_CHANNEL_18){
        sbusChannelData[17] = SBUS_DIGITAL_CHANNEL_MAX;
    }else{
        sbusChannelData[17] = SBUS_DIGITAL_CHANNEL_MIN;
    }
    if (channels->flags & SBUS_FLAG_FAILSAFE_ACTIVE){ // FAILSAFE
        // internal failsafe enabled and rx failsafe flag set
        // RX *should* still be sending valid channel data (repeated), so use it.
        return RX_FRAME_COMPLETE | RX_FRAME_FAILSAFE;
    }
    if (channels->flags & SBUS_FLAG_SIGNAL_LOSS){ // SIGNAL LOSS
        // The received data is a repeat of the last valid data so can be considered complete.
        return RX_FRAME_COMPLETE | RX_FRAME_DROPPED;
    }
    return RX_FRAME_COMPLETE;
}

// 从通道原始数值获取RC数值
static float sbusChannelsReadRawRC(uint16_t *channelData, uint8_t chan)
{
    // Linear fitting values read from OpenTX-ppmus and comparing with values received by X4R
    // http://www.wolframalpha.com/input/?i=linear+fit+%7B173%2C+988%7D%2C+%7B1812%2C+2012%7D%2C+%7B993%2C+1500%7D
    return (5 * (float)channelData[chan] / 8) + 880;
}

// SBUS 通道数组初始化(指定通道中位值)
void sbusChannelsInit(uint16_t midrc)
{
    for (uint8_t b = 0; b < SBUS_MAX_CHANNEL; b++){
        sbusChannelData[b] = (16 * midrc) / 10 - 1408; // 初始化通道数组中数值
    }
}

///////////////////////////////////////SBUS CHANNELS///////////////////////////////////////

// Receive ISR callback 串口接收中断回调函数
static void sbusDataReceive(uint16_t c, void *data)
{
    sbusFrameData_t *sbusFrameData = data; // 获取SBUS解析器结构体指针
    const timeUs_t nowUs = micros();
    const timeDelta_t sbusFrameTime = cmpTimeUs(nowUs, sbusFrameData->startAtUs);

    // 接收超时判断
    if (sbusFrameTime > (long)(SBUS_TIME_NEEDED_PER_FRAME + 500)) {
        sbusFrameData->position = 0;
    }
    if (sbusFrameData->position == 0){ // 若当前缓冲区无数据
        if (c != SBUS_FRAME_BEGIN_BYTE){ // 等待帧头
            return;
        }
        sbusFrameData->startAtUs = nowUs; // 记录接收到帧头的时间
    }
    if (sbusFrameData->position < SBUS_FRAME_SIZE){ // 接收帧数据中
        sbusFrameData->frame.bytes[sbusFrameData->position++] = (uint8_t)c; // 保存当前字节
        if (sbusFrameData->position < SBUS_FRAME_SIZE){ // 缓冲区未满
            sbusFrameData->done = false; // 未接收完毕
        } else { // 缓冲区已满
            sbusFrameData->done = true; // 帧接收完毕
        }
    }
}

// 解析通道数值并且获取解析标志位
static uint8_t sbusFrameStatus(void)
{
    if(!sbusFrameData.done){
        return RX_FRAME_PENDING;
    }
    sbusFrameData.done = false;
    // 更新sbusChannelData通道数组并且返回解析标志位
    const uint8_t frameStatus = sbusChannelsDecode(&sbusFrameData.frame.frame.channels);
    // if (!(frameStatus & (RX_FRAME_FAILSAFE | RX_FRAME_DROPPED))){
    // // 特殊情况处理
    // }
    return frameStatus;
}

// SBUS 解析器初始化
bool sbusInit(void)
{
    sbusChannelsInit(1500); // midrc 通道数组初始化
}
