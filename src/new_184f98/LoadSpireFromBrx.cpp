// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
struct BufferedStream;
#include "alloc.h"
#include "spire.h"
extern "C" {
void LoadXfmBaseFromBrx(SPIRE *, BufferedStream *);
int ReadBufferedS16(BufferedStream *stream);
void *PvAllocSwImpl__Fi(ALLOCREQ *);
void ReadBufferedVector3(BufferedStream *, void *);
void LoadOptionsFromBrx__FPvP14BufferedStream(void *pvObject, void *pbis);
}
extern "C" void LoadSpireFromBrx(SPIRE *pspire, BufferedStream *pbis)
{
    LoadXfmBaseFromBrx(pspire, pbis);
    int cvert = ReadBufferedS16(pbis);
    ALLOCREQ req;
    req.cb = cvert * sizeof(QW);
    req.cbAlign = 0x10;
    pspire->cvert = cvert;
    pspire->avert = (QW *)PvAllocSwImpl__Fi(&req);
    for (int ivert = 0; ivert < pspire->cvert; ++ivert)
        ReadBufferedVector3(pbis, pspire->avert + ivert);
    int ctri = ReadBufferedS16(pbis);
    req.cb = ctri * 3 * sizeof(s32);
    req.cbAlign = 0x10;
    pspire->ctri = ctri;
    pspire->atri = (s32 *)PvAllocSwImpl__Fi(&req);
    for (int itri = 0; itri < pspire->ctri; ++itri) {
        int *aiVert = pspire->atri + itri * 3;
        aiVert[0] = ReadBufferedS16(pbis);
        aiVert[1] = ReadBufferedS16(pbis);
        aiVert[2] = ReadBufferedS16(pbis);
    }
    req.cb = pspire->ctri * 3 * sizeof(s32);
    req.cbAlign = 0x10;
    pspire->aneighbor = (s32 *)PvAllocSwImpl__Fi(&req);
    for (int itri = 0; itri < pspire->ctri; ++itri) {
        pspire->aneighbor[itri * 3] = ReadBufferedS16(pbis);
        pspire->aneighbor[itri * 3 + 1] = ReadBufferedS16(pbis);
        pspire->aneighbor[itri * 3 + 2] = ReadBufferedS16(pbis);
    }
    LoadOptionsFromBrx__FPvP14BufferedStream(pspire, pbis);
}
