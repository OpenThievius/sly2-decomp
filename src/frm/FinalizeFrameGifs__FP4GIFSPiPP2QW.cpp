// SPDX-License-Identifier: GPL-3.0-or-later
#include "frm.h"

#define GIF_REG_AD 0xE // the GIF tag's descriptor of a register write
#define GS_FINISH 0x61 // the register whose write raises FINISH once everything before it is drawn

extern "C" {
void AddDmaEnd__4DMAS(GIFS *);
void AddPrimEnd__4GIFS(GIFS *);
void AddPrimPack__4GIFSiiUl(GIFS *, int, int, u64);
void Detach__4DMASPiPP2QW(GIFS *, int *, QW **);
void PackAD__4GIFSll(GIFS *, s64, s64);

// Ends the GIF stream with a FINISH and detaches its packet: the quadword count and the start.
void FinalizeFrameGifs__FP4GIFSPiPP2QW(GIFS *gifs, int *quadwordCount, QW **packet) {
    AddPrimPack__4GIFSiiUl(gifs, 0, 1, GIF_REG_AD);
    PackAD__4GIFSll(gifs, GS_FINISH, 0);
    AddPrimEnd__4GIFS(gifs);
    AddDmaEnd__4DMAS(gifs);
    Detach__4DMASPiPP2QW(gifs, quadwordCount, packet);
}
}
