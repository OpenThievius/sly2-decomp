/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "dmachannel.h"
#include "ee.h"
extern "C" {
void func_00241368(DMACHANNEL *);
uptr func_002413E0(uptr);
void func_00241728(DMACHANNEL *channel, void *tagAddress) {
    s32 translated;
    translated = func_002413E0(DMA_ADDRESS(tagAddress));
    func_00241368(channel);
    if (channel->tagAddress != 0xFFFFFFFF) {
        channel->tagAddress = translated;
    }
    channel->quadwords = 0;
    channel->control = (channel->control & ~0xC) | 0x105;
}
}
