// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "alo.h"
#include "asega.h"
#include "vu0inline.h"
#include "ps2inline.h"
#include "sw.h"
#include "diranim.h"
extern "C" SW B_003DD490;
struct LO;
extern "C" LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
extern "C" ASEGCHN *PchnFindAseg(ASEG *, SO *, int, int);
extern "C" void LoadDirAnimSet(DIRANIMS *pdiranims, SO *scope)
{
    if (pdiranims->fLoaded)
        return;
    for (u32 index = 0; index < 4; index++) {
        DIRCHOICE *pchoice = &pdiranims->achoice[index];
        ASEG *paseg = (ASEG *)PloFindSwObject_thunk(&B_003DD490, 4, pchoice->oid, scope);
        pchoice->paseg = paseg;
        if (paseg) {
            ASEGCHN *pchn = PchnFindAseg(paseg, scope, 1, 1);
            VectorHolder duration;
            VECTOR start, end;
            pchn->panim->GetValues(0.0f, 1.0f, &start.x, 0);
            pchn->panim->GetValues(paseg->tLength, 1.0f, &end.x, 0);
            duration = VectorHolderFromMemory(paseg->tLength);
            QW direction = ScaleByReciprocalX(VectorSub(*(QW *)&end, *(QW *)&start), duration.m_q);
            pchoice->direction = direction;
            *(u32 *)&pchoice->speed = VectorWordX(SqrtX(DotProduct(direction, direction)));
        }
    }
    pdiranims->fLoaded = 1;
}
