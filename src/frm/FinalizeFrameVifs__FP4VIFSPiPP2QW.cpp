// SPDX-License-Identifier: GPL-3.0-or-later
// QW is a class here (the symbol names say P2QW): types.h's 128-bit integer would change this function's mangled name, so its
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
struct DMAS;
void AllocStatic__4DMASiP2QW(DMAS *dmas, s32 quadwordCount, QW *memory);
void AddPrimPack__4GIFSiiUl(GIFS *, int, int, u64);
void PackAD__4GIFSll(GIFS *, s64, s64);
void EndGifPacket(GIFS *);
struct DMAS;
void AddDmaCnt__4DMAS(DMAS *dmas);
sptr WriteVifFlush(VIFS *vifs);
void AddVifGifs__4VIFSP4GIFS(VIFS *, GIFS *);
struct DMAS;
void EndDmaCnt__4DMAS(DMAS *dmas);
void EnsureVu1Code__FP4VIFSPvT1(void *vifs, char *start, char *end);
struct DMAS;
void AddDmaEndTag(DMAS *dmas);
void DetachPacketBuffer(DMAS *dmas, u32 *quadwordCount, QW **quadwords);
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
    EndGifPacket(&gifs);
    AddDmaCnt__4DMAS(vifs);
    WriteVifFlush(vifs);
    AddVifGifs__4VIFSP4GIFS(vifs, &gifs);
    EndDmaCnt__4DMAS(vifs);
    EnsureVu1Code__FP4VIFSPvT1(vifs, RO_0025E680, RO_00262320);
    AddDmaEndTag(vifs);
    DetachPacketBuffer(vifs, (u32 *)quadwordCount, packet);
}
