// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "murray.h"
#include "xp.h"
extern "C" {
extern float D_002C0A38;
extern float D_002C3C60[];
extern char B_003DD490[];
struct STEP;
void AdjustStepNewXp(STEP *pstep, XP *pxp, int iside);
void AdjustJtZapNewXp(void *, void *, int);
void func_0019E9C8(void *, void *, int);
struct SW;
XP *CloneMqList(SW *psw, XP *src);
void PrependMqList(void *unused, XP *pList, XP **ppHead);
QW ComputeCosineBetweenVectors(QW, QW);
}

extern "C" void AdjustMurrayNewXp(MURRAY *pmurray, XP *pxp, int iside)
{
    AdjustStepNewXp(pmurray, pxp, iside);
    switch (pmurray->state) {
    case MURRAYS_Zap:
        AdjustJtZapNewXp(pmurray->PvZap(), pxp, iside);
        break;
    case 0xC: {
        int charges = pmurray->field_0x1840;
        if (charges != 1) break;
        SO *pother = pxp->axpd[1 - iside].pso;
        if (pother->FIsLocked() != 0) {
            float zNormal = pxp->vecNormal.z;
            if (zNormal < 0.7f) {
                QW velocity = pmurray->GetVelocityVec();
                QW cosine = ComputeCosineBetweenVectors(velocity, pxp->normal);
                int fHit = LaneX(cosine) < D_002C0A38;
                if (fHit)
                    pmurray->field_0x1908 = charges;
            }
        }
        break;
    }
    case MURRAYS_Flop:
        if (pmurray->field_0x13D8 == 1) {
            if (0.7f < D_002C3C60[iside] * pxp->vecNormal.z) {
                void *pmq = CloneMqList((SW *)B_003DD490, pxp);
                PrependMqList(B_003DD490, (XP *)pmq, &pmurray->field_0x13E4);
            }
        }
        break;
    case MURRAYS_Pipe:
        func_0019E9C8(pmurray->PvPipe(), pxp, iside);
        break;
    }
}
