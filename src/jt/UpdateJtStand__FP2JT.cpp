/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "clock.h"
#include "sly2.h"
#include "ps2inline.h"
#include "so.h"
#include "jt.h"
#include "sma.h"
#include "xmg.h"
#include "xp.h"
float GLimitAbs(float value, float limit);
struct SM;
struct ACTADJ;
struct ALO;
/* The words of the player (Sly's region past JT) that UpdateJtStand reads: a view, not SLY, because RebuildJtXmg takes ALOs. */
struct JTSTANDVIEW {
    u8 unknown_0x0[0x1514];
    /* 0x1514 */ s32 field_0x1514;
    u8 unknown_0x1518[0x8];
    /* 0x1520 */ XMG xmgLeft;
    u8 unknown_0x1580[0x1620 - 0x1580];
    /* 0x1620 */ XMG xmgRight;
    u8 unknown_0x1680[0x19D4 - 0x1680];
    /* 0x19D4 */ ALO *rightBall;
    /* 0x19D8 */ ALO *leftBall;
    /* 0x19DC */ ALO *rightHeel;
    /* 0x19E0 */ ALO *leftHeel;
    u8 unknown_0x19E4[0xC];
    /* 0x19F0 */ ACTADJ *leftAdj;
    /* 0x19F4 */ ACTADJ *rightAdj;
};
extern "C" {
int func_001430C8(JT *);
void SetSmaMask(SMA *psma, s32 mask);

struct STEP;
void SetStepRadTarget(STEP *pstep, float rad);
void SeekSma(SMA *psma, int oid);
int FMatchJtXmg(JT *pjt, XMG *pxmg, ACTADJ *padj);
}
void RebuildJtXmg(JT *, ALO *, float, ALO *, ACTADJ *, XMG *);
void UpdateJtStand(JT *jt)
{
    JTSTANDVIEW *view = (JTSTANDVIEW *)jt;
    SetSmaMask((SMA *)jt->field_0x1034, func_001430C8(jt));
    if (jt->Slot92() == 0 && jt->psoSurface) {
        SO *psoGround = ((XP *)jt->psoSurface)->axpd[1].pso;
        union { QW q; float f[4]; } spin;
        spin.q = psoGround->Slot34();
        spin.f[2] = GLimitAbs(spin.f[2], 10.0f);
        SetStepRadTarget(jt, jt->radHeading + spin.f[2] * g_2dded0.dt);
    }
    if (view->leftAdj) {
        XMG *left = &view->xmgLeft;
        XMG *right = &view->xmgRight;
        RebuildJtXmg(jt, view->leftBall, 5.0f, view->leftHeel, view->leftAdj, left);
        RebuildJtXmg(jt, view->rightBall, 5.0f, view->rightHeel, view->rightAdj, right);
        if (FMatchJtXmg(jt, left, view->leftAdj) == 0 || FMatchJtXmg(jt, right, view->rightAdj) == 0) {
            if (view->field_0x1514 == 0 && jt->psm) {
                if (IsmsFindSmOptional__FP2SM3OID(jt->psm, 0x17C) >= 0)
                    SeekSma((SMA *)jt->field_0x1034, 0x17C);
                view->field_0x1514 = 1;
            }
        }
    }
}
