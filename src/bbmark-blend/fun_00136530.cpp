// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "bentley.h"
#include "murray.h"
#include "so.h"
#include "xf.h"
#include "carrythrow.h"
extern "C" {
extern QW g_2a2dd0;
extern MURRAY *g_2f7900;
struct LO;
void func_001A58D0(LO *plo, LO *ploParent, int grf);
void func_0012E460(void *);
void SetXfKind(void *, XF *, int);
float RadYawSo(void *);
struct STEP;
void SetStepRadTarget(STEP *pstep, float rad);
void CarryThrow_SetState(void *, int);
MATRIX4 ConvertXfMatrix4(XF *, XF *, MATRIX4 *);
QW DecomposeRotateMatrixEuler(MATRIX4 *);
ACT *func_0012DC18(void *, XF *, int, int, int, QW);
void RetractSmaRef(void *);
void ApplyAsegToHandle(void *, void *, int, void *, float, float);
}
void FixStepAngularVelocity(STEP *);

extern "C" void func_00136530(BENTLEY *pbentley, int newState)
{
    if (newState == pbentley->field_0x1800)
        return;
    switch (pbentley->field_0x1800) {
    case 0: {
        int saved9E4 = pbentley->field_0x9E4;
        func_001A58D0(pbentley, 0, 0xF);
        pbentley->field_0x9E4 = saved9E4;
        func_0012E460(&pbentley->pactLinear);
        func_0012E460(&pbentley->pactAngular);
        SetXfKind(pbentley, pbentley->pxfLinear, 2);
        SetXfKind(pbentley, pbentley->pxfAngular, 2);
        break;
    }
    case 1:
        SetStepRadTarget(pbentley, RadYawSo(pbentley));
        pbentley->fLock = 0;
        FixStepAngularVelocity(pbentley);
        break;
    }
    pbentley->field_0x1800 = newState;
    pbentley->tField1800 = g_2dded0.t;
    void *paseg = pbentley->apasegField1800[newState];
    switch (newState) {
    case -1:
        if (g_2f7900->state == 0xF && g_2f7900->stateCarry != 7)
            CarryThrow_SetState(g_2f7900->PvCarry(), CARRYTHROWS_Hold);
        return;
    case 0: {
        MATRIX4 mat;
        SO *pso = g_2f7900->psoCarry;
        void *pxf = pso->Slot32(&mat);
        mat = ConvertXfMatrix4(pbentley->axf->pxfParent, pbentley->pxfLinear->pxfParent, &mat);
        int saved9E4 = pbentley->field_0x9E4;
        pbentley->SetParent(g_2f7900, pxf, 3);
        pbentley->field_0x9E4 = saved9E4;
        pbentley->Slot35(g_2a2dd0);
        pbentley->Slot36(g_2a2dd0);
        pbentley->pactLinear = func_0012DC18(pbentley, pbentley->pxfLinear, 1, 7, 2, mat.row[3]);
        pbentley->pactAngular = func_0012DC18(pbentley, pbentley->pxfAngular, 1, 7, 2, DecomposeRotateMatrixEuler(&mat));
        break;
    }
    case 1:
        pbentley->fLock = -1;
        break;
    }
    RetractSmaRef(&pbentley->field_0x1034);
    ApplyAsegToHandle(paseg, pbentley, 9, &pbentley->field_0x1030, 0.0f, 1.0f);
    pbentley->Slot90();
}
