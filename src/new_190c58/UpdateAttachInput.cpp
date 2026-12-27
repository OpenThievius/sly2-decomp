// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "alloc.h"
#include "attach.h"
#include "carrypart.h"
#include "clock.h"
#include "geom.h"
#include "bsp.h"
#include "joy.h"
#include "lsg.h"
#include "so.h"
#include "stackframe.h"

struct ASEGA;
struct OXA;
struct XP;

/* the target of a kind 7 attach: OnReleased is called with the player when he lets go of it */
struct ATTACHVAULT : LO {
    virtual void Slot49();
    virtual void Slot50();
    virtual void OnReleased(JT *pjt);
};

extern "C" {
void *AllocateBackMemory(ALLOCREQ *);
struct LO;
s128 PosLoWorld(LO *plo);
int FFilterOxa(OXA *, GEOM *);
void bevy_camera_follow_push_out(SW *, QW, QW, int (*)(OXA *, GEOM *), OXA *, int *, GEOM ***);
int ClsgClipEdgeToObject(GEOM *, QW, QW, int, LSG *);
void func_001F38A8(struct GEOM *pgeom);
QW ComputeVertexMinimum(int, QW *);
QW ComputeVertexMaximum(int, QW *);
int PruneBsp__FP3BSPP6VECTORfPP3BSP(BSP *, BSP *, QW, float, int *, BSP **);
struct SW;
void MarkSoContactsSphereBsp(SW *psw, GEOM *pgeomSphere, GEOM *pgeomBsp, int cbspPruned, BSP *abspPruned, XP **ppxpFirst);
void MarkSoContactsBspBsp(SW *, GEOM *, GEOM *, int, BSP *, BSP *, XP **);
void FreeSwMqList__FP2SWP2MQ(SW *, XP *);
void SetAttachSubstate(ATTACH *, int);
s32 FAsegaGone(ASEGA *asega);
s32 FButtonPressedWithin(struct JOY *pjoy, u32 grfbtn, f32 dt);
s32 GrfbtnVjoyPressedWithin(JOY *pjoy, u32 grfbtn, f32 dtWithin);
void ClearVjoyPresses(char *pvjoy, int grfbtn);
struct JMP;
void SetJmpState(JMP *pjmp, int kind, int param, void *pvBody);
void StartBinoc(BINOC *binoc, int mode, void *so, void *blot);
void Carry_Attach(CARRYPART *, SO *);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
int func_001423A0(JT *);
int GetJtPower(JT *);
unsigned GrfbtnJtGadget(JT *, int);
extern SW B_003DD490;
extern QW g_2a2dc0;
extern int B_002DFBC4;
extern float D_002BF5B0;
extern float D_FLT_002BF5B4;
extern float D_FLT_002BF5B8;
}

static inline void *PvAllocStack(int cb)
{
    ALLOCREQ req;
    ALLOCREQ *preq = &req;
    req.cb = cb;
    preq->cbAlign = 0x10;
    return AllocateBackMemory(preq);
}

/* the smaller of two counts */
// steer-ok: retail holds the limit in a register and compares with slt and movn, which the inlined helper gives; a plain ?: or if folds to slti and scores 9
static inline int NMin(int a, int b)
{
    return a <= b ? a : b;
}

static inline float Length(QW v)
{
    return LaneX(SqrtX(SquaredLength(v)));
}

/* whether two points are closer than `distance` */
static inline int FWithin(QW pos, QW posOther, float distance)
{
    return Length(VectorSub(pos, posOther)) < distance;
}

/* what the pad does to the player while he is attached: jumps off, binoculars, and the end of each kind's own animation; repeats while the
   substate keeps changing */
extern "C" void UpdateAttachInput(ATTACH *pattach)
{
    JOY *pjoy = pattach->pjt->pjoy;
    int substate;
    do {
        substate = pattach->field_0x0C;
        switch (pattach->kind) {
        case 1:
            if (g_2dded0.t - pattach->tSubstate > 0.15f && FButtonPressedWithin(pjoy, 0x40, 0.25f)) {
                SetJmpState((JMP *)pattach->pjt->PvJmp(), 7, 0, pattach->ptarget);
                break;
            }
        binoc:
            if (GrfbtnVjoyPressedWithin(pjoy, 0x400, 0.15f) && pattach->pjt->FCanUseGadget(3)) {
                ClearVjoyPresses((char *)pjoy, 0x400);
                StartBinoc((BINOC *)pattach->pjt->PvBinoc(), 0, 0, 0);
            }
            break;
        case 3:
        case 4:
            if (FButtonPressedWithin(pjoy, 0x40, 0.1f))
                goto jump;
            goto binoc;
        case 7: {
            ATTACHVAULT *pvault = (ATTACHVAULT *)pattach->ptarget;
            pattach->pjt->SetMode(0);
            pvault->OnReleased(pattach->pjt);
            break;
        }
        case 8:
            switch (pattach->field_0x0C) {
            case 7:
                if (FAsegaGone((ASEGA *)pattach->pjt->field_0x1030))
                    SetAttachSubstate(pattach, 9);
                break;
            case 8:
                if (FAsegaGone((ASEGA *)pattach->pjt->field_0x1030))
                    pattach->pjt->SetMode(0);
                break;
            default: {
                char frame[16];
                CStackFrame_Construct(frame);
                LSG alsg[8];
                QW posStart = VectorAdd(PosLoWorld(pattach->pjt), pattach->pjt->posLocal);
                QW posEnd = VectorAdd(posStart, VectorScaleX(g_2a2dc0, VectorHolderFromValue(D_002BF5B0).m_q));
                int cgeom;
                GEOM **apgeom;
                int igeom;
                bevy_camera_follow_push_out(&B_003DD490, posEnd, posStart, FFilterOxa, pattach->pjt->poxa, &cgeom, &apgeom);
                for (igeom = 0; igeom < cgeom; igeom++) {
                    int clsg = ClsgClipEdgeToObject(apgeom[igeom], posStart, posEnd, 8, alsg);
                    for (int ilsg = 0; ilsg < clsg; ilsg++) {
                        if (alsg[ilsg].as[0] != 0.0f) {
                            CStackFrame_Destructor(frame, 2);
                            goto next;
                        }
                    }
                }
                {
                    int cbspMax = 0;
                    GEOM *pgeom = (GEOM *)pattach->pjt->pasegDefault;
                    GEOMSHAPE *pshape = &pgeom->shapeWorld;
                    func_001F38A8(pgeom);
                    QW posMin = ComputeVertexMinimum(pshape->cpos, pshape->apos);
                    QW posMax = ComputeVertexMaximum(pshape->cpos, pshape->apos);
                    bevy_camera_follow_push_out(&B_003DD490, posMin, posMax, FFilterOxa, pattach->pjt->poxa, &cgeom, &apgeom);
                    for (igeom = 0; igeom < cgeom; igeom++) {
                        int cbsp = apgeom[igeom]->bsp.field_0x4;
                        cbspMax = cbsp < cbspMax ? cbspMax : cbsp;
                    }
                    cbspMax = NMin(0x1555, cbspMax);
                    BSP *absp = (BSP *)PvAllocStack(cbspMax * sizeof(BSP));
                    QW half = VectorHolderFromFloat(0.5f).m_q;
                    QW posCenter = BlendX(half, posMin, half, posMax);
                    float radius = Length(VectorSub(posCenter, posMin));
                    for (igeom = 0; igeom < cgeom; igeom++) {
                        GEOM *pgeomOther = apgeom[igeom];
                        XP *pxp = 0;
                        if (pgeomOther->grf & GEOM_SPHERE) {
                            MarkSoContactsSphereBsp(&B_003DD490, pgeomOther, pgeom, 0, 0, &pxp);
                        } else {
                            int cbspLeft = cbspMax;
                            BSP *pbspNext = absp;
                            if (PruneBsp__FP3BSPP6VECTORfPP3BSP(pgeomOther->bsp.absp, (BSP *)0x7FFFFFFF, posCenter, radius, &cbspLeft, &pbspNext) == 2) {
                                int cbsp = pbspNext - absp;
                                pbspNext--;
                                MarkSoContactsBspBsp(&B_003DD490, pgeom, pgeomOther, cbsp, pgeomOther->bsp.absp, pbspNext, &pxp);
                            }
                        }
                        if (pxp != 0) {
                            FreeSwMqList__FP2SWP2MQ(&B_003DD490, pxp);
                            CStackFrame_Destructor(frame, 2);
                            goto next;
                        }
                    }
                    SetAttachSubstate(pattach, 8);
                }
                CStackFrame_Destructor(frame, 2);
                break;
            }
            }
            break;
        case 9:
            if (FWithin(PosLoWorld(pattach->ptarget), PosLoWorld(((CARRYPART *)pattach->carry)->source), D_FLT_002BF5B4)) {
                Carry_Attach((CARRYPART *)pattach->carry, (SO *)pattach->ptarget);
                pattach->pjt->SetMode(0);
            }
            break;
        case 10:
            if (pattach->pjt->field_0x1030 == 0 || FAsegaGone((ASEGA *)pattach->pjt->field_0x1030)) {
                pattach->pjt->SetMode(0);
            } else if (g_2dded0.t - pattach->t > D_FLT_002BF5B8 && (pattach->pjt->pjoy->uStick > 0.0f || (pattach->pjt->pjoy->grfbtn & (JOYBTN_Triangle | JOYBTN_Cross | JOYBTN_Square)))) {
                pattach->pjt->SetMode(0);
                return;
            }
            break;
        case 11:
        case 12:
            if (pattach->pjt->field_0x1030 == 0 || FAsegaGone((ASEGA *)pattach->pjt->field_0x1030))
                pattach->pjt->SetMode(0);
            break;
        case 5:
            if (FIsBasicDerivedFrom(pattach->ptarget, 0xB) && func_001423A0(pattach->pjt)) {
                pattach->pjt->field_0xF5C = pattach->ptarget;
                pattach->pjt->sPipe = pattach->value;
                pattach->pjt->SetMode(8);
            }
            break;
        case 2:
            if (GetJtPower(pattach->pjt) <= 0)
                pattach->pjt->SetMode(0);
            else if (pattach->pjt->focusMode == 4)
                pattach->pjt->SetMode(0);
            else if ((B_002DFBC4 & 1) == 0 && !(pjoy->grfbtn & GrfbtnJtGadget(pattach->pjt, 0x28)))
                pattach->pjt->SetMode(0);
            break;
        default:
            if (FButtonPressedWithin(pjoy, 0x40, 0.1f)) {
            jump:
                SetJmpState((JMP *)pattach->pjt->PvJmp(), 1, 0, 0);
            } else if (GrfbtnVjoyPressedWithin(pjoy, 0x400, 0.15f) && pattach->pjt->FCanUseGadget(3) && (pattach->kind == 0 || pattach->kind == 13)) {
                ClearVjoyPresses((char *)pjoy, 0x400);
                StartBinoc((BINOC *)pattach->pjt->PvBinoc(), 0, 0, 0);
            } else if (pattach->noHold == 0 && (B_002DFBC4 & 1) == 0 && !(pjoy->grfbtn & JOYBTN_Circle)) {
                pattach->pjt->SetMode(0);
            }
            break;
        }
    next:;
    } while (pattach->field_0x0C != substate && pattach->field_0x0C != -1);
}
