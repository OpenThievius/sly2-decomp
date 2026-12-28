// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "jt.h"
#include "cm.h"
struct JTPIPE;
extern "C" void func_0019E9D8(JTPIPE *, QW *);
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern "C" void func_00141588(JT *pjt, VECTOR *ppos)
{
    if (pjt->field_0xF54 != -1) {
        func_0019E9D8((JTPIPE *)&pjt->field_0xF50, (QW *)ppos);
        return;
    }
    *(QW *)ppos = PosLoWorld(pjt);
    float z;
    if (pjt->psoSurface != 0) {
        z = pjt->vecWorld.z + pjt->field_0x1048;
    } else {
        if (pjt->jmpState == 0x14 || g_cm.fCut != 0 || g_cm.psoCpdefi != pjt) {
            ppos->z += (pjt->vecLocal.z + pjt->field_0x1048);
            return;
        }
        z = pjt->zCpdefiGoal;
    }
    ppos->z = z;
}
