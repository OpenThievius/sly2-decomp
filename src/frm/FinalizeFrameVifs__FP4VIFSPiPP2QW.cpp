// SPDX-License-Identifier: GPL-3.0-or-later
// QW is a class in retail (the symbols say P2QW): types.h's 128-bit integer would change this function's mangled name, so its
// typedef is renamed away for this file.
#define QW QW_TYPEDEF_UNUSED
#include "types.h"
#undef QW
#ifndef __mips__
#define QW QW_CLASS /* host: types.h may already be in (a forced include) and hold the name for its typedef; the class takes another */
#endif
struct QW { char b[16]; } __attribute__((aligned(16)));
#include "gifs.h"
#include "vifs.h"
extern "C" {
void AllocStatic__4DMASiP2QW(GIFS *, int, QW *);
void AddPrimPack__4GIFSiiUl(GIFS *, int, int, u64);
void PackAD__4GIFSll(GIFS *, s64, s64);
void AddPrimEnd__4GIFS(GIFS *);
void AddDmaCnt__4DMAS(VIFS *);
void AddVifFlush__4VIFS(VIFS *);
void AddVifGifs__4VIFSP4GIFS(VIFS *, GIFS *);
void EndDmaCnt__4DMAS(VIFS *);
void EnsureVu1Code__FP4VIFSPvT1(VIFS *, void *, void *);
void AddDmaEnd__4DMAS(VIFS *);
void Detach__4DMASPiPP2QW(VIFS *, int *, QW **);
extern char RO_0025E680[]; // the VU1 microprograms, from here
extern char RO_00262320[]; // to here
}

#define GIF_REG_AD 0xE // the GIF tag's descriptor of a register write
#define GS_FINISH 0x61 // the register whose write raises FINISH once everything before it is drawn
#define FINISH_PACKET_QUADWORDS 8

// Ends the VIF stream with a FINISH, puts the VU1 microprograms back for the next frame and detaches the packet.
void FinalizeFrameVifs(VIFS *vifs, int *quadwordCount, QW **packet)
{
    QW buffer[FINISH_PACKET_QUADWORDS];
    GIFS gifs;
    AllocStatic__4DMASiP2QW(&gifs, FINISH_PACKET_QUADWORDS, buffer);
    AddPrimPack__4GIFSiiUl(&gifs, 0, 1, GIF_REG_AD);
    PackAD__4GIFSll(&gifs, GS_FINISH, 0);
    AddPrimEnd__4GIFS(&gifs);
    AddDmaCnt__4DMAS(vifs);
    AddVifFlush__4VIFS(vifs);
    AddVifGifs__4VIFSP4GIFS(vifs, &gifs);
    EndDmaCnt__4DMAS(vifs);
    EnsureVu1Code__FP4VIFSPvT1(vifs, RO_0025E680, RO_00262320);
    AddDmaEnd__4DMAS(vifs);
    Detach__4DMASPiPP2QW(vifs, quadwordCount, packet);
}
