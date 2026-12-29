// SPDX-License-Identifier: GPL-3.0-or-later
#include "bis.h"
#include "alloc.h"
#include "sw.h"
#define EPISODE_RECORD_COUNT 9

struct LEVELLIST { s32 c; s16 *as; };
extern "C" {
void *PvAllocSwImpl__Fi(ALLOCREQ *);
void *AllocateZeroedFrontMemory(ALLOCREQ *);
int ReadBufferedBlock64(void *stream, void *destination);
extern s32 g_clevel;
extern s32 g_cepisode;
extern LEVELID *g_alevelid;
extern s32 *g_aiepisodeLevel;
extern s32 *B_003E1C48;
extern LEVELLIST *g_asavepathLevel;
extern LEVELID *g_alevelidEpisode;
}
static inline void *PvAllocSw(ALLOCREQ *preq, int cb, int cbAlign)
{
    preq->cb = cb;
    preq->cbAlign = cbAlign;
    return PvAllocSwImpl__Fi(preq);
}
extern "C" void LoadLevelTableFromBrx(void *unused, BufferedStream *pbis)
{
    ALLOCREQ req;
    g_clevel = pbis->ReadU32();
    g_cepisode = pbis->ReadU32();
    g_alevelid = (LEVELID *)PvAllocSw(&req, g_clevel * sizeof(LEVELID), 0x10);
    g_aiepisodeLevel = (s32 *)PvAllocSw(&req, g_clevel * sizeof(s32), 0x10);
    B_003E1C48 = (s32 *)PvAllocSw(&req, g_clevel * sizeof(s32), 0x10);
    g_asavepathLevel = (LEVELLIST *)PvAllocSw(&req, g_clevel * sizeof(LEVELLIST), 0x10);
    req.cb = EPISODE_RECORD_COUNT * sizeof(LEVELID);
    req.cbAlign = 0x10;
    g_alevelidEpisode = (LEVELID *)AllocateZeroedFrontMemory(&req);
    for (int ilevel = 0; ilevel < g_clevel; ilevel++) {
        ReadBufferedBlock64(pbis, &g_alevelid[ilevel]);
        g_aiepisodeLevel[ilevel] = pbis->ReadU8();
        B_003E1C48[ilevel] = pbis->ReadU8();
        if (pbis->ReadU8())
            g_alevelidEpisode[g_aiepisodeLevel[ilevel]] = g_alevelid[ilevel];
        LEVELLIST *plist = &g_asavepathLevel[ilevel];
        plist->c = pbis->ReadU8();
        plist->as = (s16 *)PvAllocSw(&req, plist->c * sizeof(s16), 0x10);
        for (int ientry = 0; ientry < plist->c; ientry++)
            plist->as[ientry] = pbis->ReadU16();
    }
}
