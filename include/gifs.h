/* SPDX-License-Identifier: GPL-3.0-or-later */
/* GIFS, the GS packet builder (src/gifs/__4GIFS_file.cpp): a DMAS (dmas.h) with the state of the open GIF primitive after it. It
   overrides DMAS's one virtual, EndPrim(int eop), which closes the open primitive (retail's vtable at 0x2CF508).
   C++ only. */
#ifndef SLY2_GIFS_H
#define SLY2_GIFS_H
#include "dmas.h"

struct GIFS : DMAS {
    /* 0x1C */ u64 *pdwTag;   /* the open primitive's tag (AddPrimPack), 0 when closed; AddPrimList keeps the list entry here */
    /* 0x20 */ s32 creg;      /* registers per loop of the open primitive */
    /* 0x24 */ s32 cregAll;   /* registers written so far: CheckReg counts them, EndPrim divides by creg for the loop count */
    GIFS();
    virtual void EndPrim(int eop);
    void AddPrimPack(int, int, u64);
    void CheckReg(int, int);
    void ListUV(int, int);
    void ListXYZF(int, int, int, int);
    void PackAD(s64 addr, s64 data);
    void PackRGBA(unsigned int rgba);
    void PackSTQ(f32 s, f32 t, f32 q);
    void ListRGBAQ(unsigned int rgba, float q);
    void PackXYZF(int x, int y, int z, int f);
};

#if defined(__mips__)
typedef char check_GIFS_size[(sizeof(GIFS) == 0x28) ? 1 : -1];
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void EndGifPacket(GIFS *gifs);
}
#endif

#endif
