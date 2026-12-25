// SPDX-License-Identifier: GPL-3.0-or-later
#include "alloc.h"
#include "tn.h"
#include "crv.h"
#include "ploarray.h"
#include "stackframe.h"

#define CAMERA_STEP_BYTES 0x90
#define MAX_CAMERA_STEPS 4
#define CLASS_ID_ALO 0x30
#define DESTROY_STACK_FRAME 2 // CStackFrame_Destructor's flag for an object on the stack
#define CURVE_FLAG_SET 0x200000000000000UL
#define TUNNEL_FLAG_CURVE 2

extern "C" {
void LoadXfmBaseFromBrx(void *, void *);
void ReadMeshFromStream(void *, void *);
void ReadFaceTree(void *, void *, void *);
void *AllocateBackMemory(ALLOCREQ *);
void *PvAllocSwCopyImpl__FiPv(ALLOCREQ *, void *);
void SelectCameraZoneStep(void *, int);
void ClearCameraZoneStep(void *);
void LoadOptionsFromBrx__FPvP14BufferedStream(void *, void *);
PLOARRAY *InitPloarray(PLOARRAY *);
void LoadPloarrayFromBrx(void *, void *, PLOARRAY *);
}

// Reads a tunnel: its geometry and BSP, its options (which add camera steps to a stack copy, then kept in the world heap) and its
// curve, the one object it may hold.
extern "C" void LoadCameraZone(TN *tn, void *stream)
{
    char frame[0x10];
    PLOARRAY objects;
    int align = 0x10;
    u8 *geom = tn->geom;
    LoadXfmBaseFromBrx(tn, stream);
    ReadMeshFromStream(stream, geom);
    ReadFaceTree(stream, geom, tn->bspc);
    CStackFrame_Construct(frame);
    ALLOCREQ *request = (ALLOCREQ *)&objects;
    request->cb = MAX_CAMERA_STEPS * CAMERA_STEP_BYTES;
    request->cbAlign = align;
    tn->pstep = AllocateBackMemory(request);
    SelectCameraZoneStep(tn, CLASS_ID_ALO);
    LoadOptionsFromBrx__FPvP14BufferedStream(tn, stream);
    ClearCameraZoneStep(tn);
    request->cb = tn->cstep * CAMERA_STEP_BYTES;
    request->cbAlign = align;
    void *steps = PvAllocSwCopyImpl__FiPv(request, tn->pstep);
    tn->fStepsFixed = 1;
    tn->pstep = steps;
    tn->pstepCurrent = steps;
    InitPloarray(&objects);
    LoadPloarrayFromBrx(tn, stream, &objects);
    if (objects.cplo != 0) {
        if (objects.cplo == 1) {
            CRV *curve = (CRV *)*objects.aplo;
            tn->pcrv = curve;
            curve->grfo |= CURVE_FLAG_SET;
        }
    }
    if (tn->pcrv == 0)
        tn->flags &= ~TUNNEL_FLAG_CURVE;
    CStackFrame_Destructor(frame, DESTROY_STACK_FRAME);
}
