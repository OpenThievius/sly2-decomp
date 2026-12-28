// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "po.h"
#include "cm.h"
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"

extern CM B_002DDF40;          /* the camera manager */
extern float D_002BD450[4];    /* [0]: how far a point may move before the pass restarts */

extern "C" void AppendDlEntry(DL *pdl, void *pv);
extern "C" void RemoveDlEntry(DL *pdl, void *pv);
extern "C" {
PO *PpoSwFocusBase(SW *psw);
struct LO;
s128 PosLoWorld(LO *plo);
void RemoveSwRootRaw(SW *psw, void *proot);
void RetractSwRoot(SW *psw, void *proot);
int FFindDlEntry(DL *pdl, void *pv);
}

/* The world's per-frame update of its root objects: each is entered in or removed from dlRootNext by its LOACTIVE kind. A root whose
   object cannot change before the pass restarts is retracted, past field_0x39A4, and skipped until then. The pass restarts when the camera
   or the focus object has moved too far since it began, or the camera's zones changed. */
extern "C" void func_00147F40(SW *psw)
{
    QW posCamera = B_002DDF40.mat.row[3];
    s32 grfzone = B_002DDF40.field_0x14;
    QW posFocus;
    DLI dli;
    int fActive;

    PO *ppoFocus = PpoSwFocusBase(psw);
    if (ppoFocus != 0) {
        posFocus = PosLoWorld(ppoFocus);
    } else {
        posFocus = posCamera;
    }

    float dposCamera = LaneX(SqrtX(SquaredLength(VectorSub(posCamera, psw->posCameraPass))));
    float dposFocus = LaneX(SqrtX(SquaredLength(VectorSub(posFocus, psw->posFocusPass))));
    if (D_002BD450[0] < dposCamera || D_002BD450[0] < dposFocus || grfzone != psw->grfzonPass) {
        psw->field_0x39A4 = 0;
        psw->grfzonPass = grfzone;
        psw->posCameraPass = posCamera;
        psw->posFocusPass = posFocus;
    }

    PushDli(&dli, &psw->dlRoot);
    for (ROOT *proot = (ROOT *)PvStep(&dli); proot != psw->field_0x39A4; proot = (ROOT *)PvStep(&dli)) {
        LO *plo = proot->plo;
        DL *pdlNext;
        QW pos;
        float dist;
        s64 kind = LO_ACTIVE_KIND(plo->grfo);

        switch (kind) {
        case LOACTIVE_Never:
            fActive = 0;
            RemoveSwRootRaw(psw, proot);
            break;
        case LOACTIVE_Always:
            fActive = 1;
            RemoveSwRootRaw(psw, proot);
            break;
        case LOACTIVE_NearCamera:
            if (!(grfzone & plo->grfoBytes.grfzon)) {
                fActive = 0;
                RetractSwRoot(psw, proot);
            } else {
                pos = PosLoWorld(plo);
                dist = LaneX(SqrtX(SquaredLength(VectorSub(pos, posCamera)))) - plo->radius;
                fActive = dist < 0.0f;
                if (D_002BD450[0] < __builtin_fabsf(dist) - dposCamera) {
                    RetractSwRoot(psw, proot);
                }
            }
            break;
        case LOACTIVE_NearFocus:
            if (!(grfzone & plo->grfoBytes.grfzon)) {
                fActive = 0;
            } else {
                pos = PosLoWorld(plo);
                dist = LaneX(SqrtX(SquaredLength(VectorSub(pos, posFocus)))) - plo->radius;
                fActive = dist < 0.0f;
                if (D_002BD450[0] < __builtin_fabsf(dist) - dposFocus) {
                    RetractSwRoot(psw, proot);
                }
            }
            break;
        }

        pdlNext = &psw->dlRootNext;
        if (fActive != FFindDlEntry(pdlNext, proot)) {
            if (fActive != 0) {
                AppendDlEntry(pdlNext, proot);
                plo->Slot23();
            } else {
                plo->RemoveAloHierarchy();
                RemoveDlEntry(pdlNext, proot);
            }
        }
    }
    PopDli(&dli);
}
