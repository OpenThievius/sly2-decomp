/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "step.h"
#include "stepguard.h"
/* STEP::Slot82 as a vtable entry */
struct SLOT82ENTRY { short delta; short index; void (*fn)(void *, int, void *, QW, QW, QW); };
struct SLOT82VT { u8 unknown_0x0[0x290]; SLOT82ENTRY slot; };
struct VOBJ { u8 unknown_0x0[0xC]; SLOT82VT *vt; };
extern "C" {
extern QW g_2a2da0;
void func_001F4FA8(void);
void GetPathPosFromS(void *, float, QW *, QW *);
struct LO;
s128 PosLoWorld(LO *plo);
MATRIX4 *PmatLoWorld(LO *plo);
void AddGuardPathAxisXps(STEPGUARD *guard)
{
    QW position;
    QW tangent;
    func_001F4FA8();
    switch (guard->modePath) {
    case 0: {
        GetPathPosFromS(guard->ptargetPath, guard->sPath, &position, &tangent);
        guard->Slot82(0x22, guard->ptargetPath, position, tangent, *guard->ppos);
        break;
    }
    case 1: {
        GetPathPosFromS(guard->ptargetPath, guard->sPath, &position, &tangent);
        QW pos = position;
        QW dir = tangent;
        guard->Slot82(7, guard->ptargetPath, pos, dir, PosLoWorld((LO *)guard->prefPath));
        break;
    }
    case 2: {
        SLOT82ENTRY *slot = &((VOBJ *)guard)->vt->slot;
        char *self = (char *)guard + slot->delta;
        QW pos = PosLoWorld((LO *)guard->ptargetPath);
        QW dir = PmatLoWorld((LO *)guard->ptargetPath)->row[0];
        slot->fn(self, 7, guard->ptargetPath, pos, dir, PosLoWorld((LO *)guard->prefPath));
        break;
    }
    case 3: {
        SLOT82ENTRY *slot = &((VOBJ *)guard)->vt->slot;
        char *self = (char *)guard + slot->delta;
        QW pos = PosLoWorld((LO *)guard->ptargetPath);
        slot->fn(self, 7, guard->ptargetPath, pos, g_2a2da0, *guard->ppos);
        break;
    }
    }
}
}
