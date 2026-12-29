// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "guard.h"
#include "stepguard.h"
#include "sw.h"
#include "asega.h"
#include "diranim.h"
extern SW g_sw;
extern "C" {
void LoadDirAnimSet(DIRANIMS *pdiranims, SO *scope);
void LoadJumpAnim(JUMPANIM *pjumpanim, LO *owner);
LO *PloFindSwObject_thunk(SW *, int, int, LO *);
struct BASIC;
s32 CidGetBasic(BASIC *pbasic);
ASEGEVENT *PeaFindAsegLabel(ASEG *, int);
void *PvAllocJumpAnim(u32 cb);
void InitJumpAnim(struct JUMPANIM *pjumpanim);
}

extern "C" void BindAnimref(ANIMREF *ref, STEPGUARD *owner)
{
    switch (ref->kind) {
    case 3:
        LoadDirAnimSet((DIRANIMS *)ref->pdata, owner);
        return;
    case 2:
        LoadJumpAnim((JUMPANIM *)ref->pdata, owner);
        return;
    }
    LO *plo = PloFindSwObject_thunk(&g_sw, 4, ref->oid, owner);
    if (plo != 0) {
        switch (CidGetBasic(plo)) {
        case 0x6D:
            if (PeaFindAsegLabel((ASEG *)plo, 0x22) != 0) {
                ref->kind = 2;
                ref->pdata = PvAllocJumpAnim(sizeof(JUMPANIM));
                InitJumpAnim((JUMPANIM *)ref->pdata);
                ((JUMPANIM *)ref->pdata)->pobject = plo;
                LoadJumpAnim((JUMPANIM *)ref->pdata, owner);
                if ((s32)ref->grf == -1) ref->grf = 0;
            } else {
                ref->pdata = plo;
                ref->kind = 0;
            }
            return;
        case 0x6F:
            ref->kind = 1;
            ref->pdata = plo;
            if ((s32)ref->grf == -1) ref->grf = 0;
            return;
        default:
            ref->kind = -1;
            return;
        }
    }
    ref->kind = -1;
}
