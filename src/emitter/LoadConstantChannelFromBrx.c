/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"

struct BufferedStream;

/* an animation channel that holds one value: its vtable is D_002CA8A0 (src/data/ac.cpp), this function is its slot 3 */
struct CONSTANTCHANNEL {
    u8 unknown_0x0[4];
    f32 value;
};

float ReadBufferedFloat(struct BufferedStream *stream);

void LoadConstantChannelFromBrx(struct CONSTANTCHANNEL *channel, void *stream) {
    channel->value = ReadBufferedFloat(stream);
}
