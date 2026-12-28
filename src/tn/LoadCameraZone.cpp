// SPDX-License-Identifier: GPL-3.0-or-later
#include "alloc.h"
#include "tn.h"
#include "crv.h"
#include "ploarray.h"
#include "stackframe.h"
#include "so.h"
#include "tnfn.h"
#include "brx_api.h"
struct GEOMSHAPE;
struct XFM;

#define DESTROY_STACK_FRAME 2 // CStackFrame_Destructor's flag for an object on the stack
#define CURVE_FLAG_SET 0x200000000000000UL

extern "C" {
void LoadXfmBaseFromBrx(XFM *pxfm, void *pbis);
void ReadMeshFromStream(BufferedStream *stream, GEOMSHAPE *mesh);
void ReadFaceTree(void *, void *, void *);
void *AllocateBackMemory(ALLOCREQ *);
void *PvAllocSwCopyImpl__FiPv(ALLOCREQ *, void *);
void SelectCameraZoneStep(TN *tn, int classId);
void ClearCameraZoneStep(struct TN *tn);
void LoadPloarrayFromBrx(XFM *pxfm, void *pbis, PLOARRAY *pploarray);
}

// Reads a tunnel: its geometry and BSP, its options (which add camera steps to a stack copy, then kept in the world heap) and its
// curve, the one object it may hold. Without a curve it has no reverse view.
extern "C" void LoadCameraZone(TN *tn, void *stream)
{
    char frame[0x10];
    PLOARRAY objects;
    int align = 0x10;
    u8 *geom = tn->geom;
    LoadXfmBaseFromBrx((XFM *)tn, stream);
    ReadMeshFromStream((BufferedStream *)stream, (GEOMSHAPE *)geom);
    ReadFaceTree(stream, geom, tn->bspc);
    CStackFrame_Construct(frame);
    ALLOCREQ *request = (ALLOCREQ *)&objects; // the request is built in the space the object array takes later
    request->cb = MAX_CAMERA_STEPS * sizeof(TNFN);
    request->cbAlign = align;
    tn->pstep = AllocateBackMemory(request);
    SelectCameraZoneStep(tn, CID_SO);
    LoadOptionsFromBrx__FPvP14BufferedStream(tn, stream);
    ClearCameraZoneStep(tn);
    request->cb = tn->cstep * sizeof(TNFN);
    request->cbAlign = align;
    void *steps = PvAllocSwCopyImpl__FiPv(request, tn->pstep);
    tn->fStepsFixed = 1;
    tn->pstep = steps;
    tn->pstepCurrent = steps;
    InitPloarray(&objects);
    LoadPloarrayFromBrx((XFM *)tn, stream, &objects);
    if (objects.cplo != 0) {
        if (objects.cplo == 1) {
            CRV *curve = (CRV *)*objects.aplo;
            tn->pcrv = curve;
            curve->grfo |= CURVE_FLAG_SET;
        }
    }
    if (tn->pcrv == 0)
        tn->flags &= ~FTND_REVERSE;
    CStackFrame_Destructor(frame, DESTROY_STACK_FRAME);
}
