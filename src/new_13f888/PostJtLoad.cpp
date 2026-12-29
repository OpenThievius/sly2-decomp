// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "alloc.h"
#include "pmfarg.h"
#include "jt.h"
#include "xf.h"
#include "sw.h"
#include "soproperty.h"
extern "C" {
struct STEP;
void PostStepLoad(STEP *pstep);
struct SOPROPERTY;
void SetSoProperties(SO *pso, int cproperty, const SOPROPERTY *aproperty);
struct JMP;
void PostLoadJmp(JMP *pjmp);
struct ATTACH;
void LoadAttach(ATTACH *pattach);
void func_0019F3F0(void *);
void PostJtLoadZap__FP2JT(void *);
void PostBinocLoad(BINOC *pbinoc);
struct CARRYTHROW;
void CarryThrow_EnsureBlends(CARRYTHROW* pcarry);
struct JTPIPEBLEND;
void PostJtLoadPipe(JTPIPEBLEND *ppipe);
int CploFindSwObjects_thunk(SW *, int, int, void *, int, void **);
void *AllocateZeroedFrontMemory(ALLOCREQ *);
void bevy_player_p18_gadget_refill(JT *pjt, int fForce);
extern "C" struct ALERT *PalertEnsure(struct BASIC *palo);
void SetSoMass__FP2SOf(void *, float);
struct LO;
s128 PosLoWorld(LO *plo);
MATRIX4 *PmatLoWorld(LO *plo);
void QueueSwCallback(SW *, void *, PMFARG, int);
void LoadJtGadgetSlots(JT *);
extern SW g_sw;
extern SOPROPERTY g_asopropertyJt[];
extern const PMFCONSTANT D_002A4D10;
}
extern "C" void PostJtLoad(JT *self)
{
    void *found[16];
    ALLOCREQ request;
    QW matRoot[3];
    PostStepLoad(self);
    SetSoProperties(self, 0x35, g_asopropertyJt);
    PostLoadJmp((JMP *)self->PvJmp());
    LoadAttach((ATTACH *)self->PvAttach());
    func_0019F3F0(self->PvPart9E0());
    PostJtLoadZap__FP2JT(self->PvZap());
    PostBinocLoad((BINOC *)self->PvBinoc());
    CarryThrow_EnsureBlends((CARRYTHROW *)self->PvCarry());
    PostJtLoadPipe((JTPIPEBLEND *)self->PvPipe());
    int count = CploFindSwObjects_thunk(&g_sw, 0x401, 0x2AB, self, 0x10, found);
    if (count != 0) {
        ALLOCREQ *prequest = &request;
        prequest->cb = count * sizeof(JTLOENTRY);
        self->cloentry = count;
        prequest->cbAlign = 0x10;
        JTLOENTRY *objects = (JTLOENTRY *)AllocateZeroedFrontMemory(prequest);
        self->aloentry = objects;
        for (int index = 0; index < count; index++) {
            LO *object = (LO *)found[index];
            self->aloentry[index].plo = object;
            self->aloentry[index].plo->Remove();
        }
    }
    self->SetPlayable(0);
    self->Slot104();
    LoadJtGadgetSlots(self);
    bevy_player_p18_gadget_refill(self, g_sw.loadreq.grf & 4);
    self->field_0x1088 = (GADGETSTATE *)PalertEnsure(self);
    SetSoMass__FP2SOf(self, 0.25f);
    if (self->axf->dof == 0) {
        QW position = PosLoWorld(self);
        MATRIX4 *matrix = PmatLoWorld(self);
        matRoot[0] = matrix->row[0];
        matRoot[1] = matrix->row[1];
        matRoot[2] = matrix->row[2];
        XF *pxf = self->axf;
        memset(pxf, 0, sizeof(pxf->mat));
        pxf->mat.mat[3][3] = 1.0f;
        pxf->mat.mat[2][2] = 1.0f;
        pxf->mat.mat[1][1] = 1.0f;
        pxf->mat.mat[0][0] = 1.0f;
        int serial = g_sw.generation + 1;
        g_sw.generation = serial;
        self->axf->generation = serial;
        self->UpdateXfWorldHierarchy();
        self->TranslateToPos(position);
        self->Slot30(matRoot);
    }
    QueueSwCallback(&g_sw, self, PMF_ARG(D_002A4D10, D_002A4D10.value), 0);
}
