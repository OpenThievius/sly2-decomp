// SPDX-License-Identifier: GPL-3.0-or-later
#include "frm.h"
#include "gifs.h"

#define GIF_REG_AD 0xE // the GIF tag's descriptor of a register write
#define GS_FINISH 0x61 // the register whose write raises FINISH once everything before it is drawn

extern "C" {
struct DMAS;
void AddDmaEndTag(DMAS *dmas);
void AddPrimPack__4GIFSiiUl(GIFS *, int, int, u64);
void DetachPacketBuffer(GIFS *, int *, QW **);
void PackAD__4GIFSll(GIFS *, s64, s64);

// Ends the GIF stream with a FINISH and detaches its packet: the quadword count and the start.
void CloseDrawBuffer(GIFS *gifs, int *quadwordCount, QW **packet) {
    AddPrimPack__4GIFSiiUl(gifs, 0, 1, GIF_REG_AD);
    PackAD__4GIFSll(gifs, GS_FINISH, 0);
    EndGifPacket(gifs);
    AddDmaEndTag(gifs);
    DetachPacketBuffer(gifs, quadwordCount, packet);
}
}
