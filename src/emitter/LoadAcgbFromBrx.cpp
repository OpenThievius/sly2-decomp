// SPDX-License-Identifier: GPL-3.0-or-later
#include "alloc.h"
#include "acr.h"
class BufferedStream;

/* a key of an animation channel: its time, value and the two floats that shape the curve there */
struct CHANNELKEY {
    float time;
    float value;
    float firstShape;
    float secondShape;
};

/* an animation channel that follows keys */
struct KEYCHANNEL {
    /* 0x0 */ int field_0x0;
    /* 0x4 */ int keyCount;
    /* 0x8 */ CHANNELKEY *keys;
};

extern "C" {
u16 ReadBufferedU16(BufferedStream *stream);
float ReadBufferedFloat(BufferedStream *stream);
void *AllocateZeroedFrontMemory(ALLOCREQ *request);
}

/* Reads the channel's keys from the level file; their times are stored in frames. */
extern "C" void LoadAcgbFromBrx(KEYCHANNEL *channel, BufferedStream *stream)
{
    int index = 0;
    int keyCount = ReadBufferedU16(stream);
    ALLOCREQ request;
    request.cb = keyCount * sizeof(CHANNELKEY);
    request.cbAlign = 0x10;
    channel->keyCount = keyCount;
    channel->keys = (CHANNELKEY *)AllocateZeroedFrontMemory(&request);
    while (index < channel->keyCount) {
        CHANNELKEY *key = &channel->keys[index];
        index++;
        int frame = ReadBufferedU16(stream);
        key->time = (float)frame * ACR_FRAME_SECONDS;
        key->value = ReadBufferedFloat(stream);
        key->firstShape = ReadBufferedFloat(stream);
        key->secondShape = ReadBufferedFloat(stream);
    }
}
