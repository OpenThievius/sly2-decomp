// SPDX-License-Identifier: GPL-3.0-or-later
// func_00147F40: the world's per-frame root update (UpdateSw calls it). It takes the camera's position and zone mask (CM::mat
// row 3, CM::field_0x14) and the focus object's position, and when either point moved more than 500 units since the last full
// pass, or the zone mask changed, restarts the pass (SW::field_0x39A4 = 0) and records the new points. Then it walks the root
// list (SW::dlRoot) up to field_0x39A4 and decides for each root whether its object is active, from the object's kind
// (LO::grfo bits 52 to 55): 1 always, 2 never (both leave the root list), 0 near the camera, 3 near the focus (within
// LO::field_0x38, and only in the camera's zones). A root far from where it was last judged is retracted (RetractSwRoot, moved to
// the end and judged again later). An object that changes state is entered in or removed from SW::dlRootNext and told through
// LO slot 23 or slot 22.
#include "sw.h"
#include "po.h"
#include "cm.h"
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"

extern CM B_002DDF40;          /* the camera manager */
extern float D_002BD450[4];    /* 500.0: how far a point may move before the pass restarts */

extern "C" {
PO *PpoSwFocusBase(SW *psw);
QW PosLoWorld(LO *plo);
void RemoveSwRootRaw(SW *psw, void *proot);
void RetractSwRoot(SW *psw, void *proot);
int FFindDlEntry(DL *pdl, void *pv);
void AppendDlEntry(DL *pdl, void *pv);
void RemoveDlEntry(DL *pdl, void *pv);
}

/* SW fields this function reads that sw.h does not have yet (proposed: grfzonePass at 0x39A8, posCameraPass at 0x39B0,
   posFocusPass at 0x39C0), read from the gap that holds them. */
static inline s32 *PgrfzonePass(SW *psw) { return (s32 *)&psw->unknown_0x39A8[0x0]; }
static inline QW *PposCameraPass(SW *psw) { return (QW *)&psw->unknown_0x39A8[0x8]; }
static inline QW *PposFocusPass(SW *psw) { return (QW *)&psw->unknown_0x39A8[0x18]; }

/* LO byte 0x2D (bits 40 to 47 of grfo, read as a byte): the zones the object belongs to (proposed LO field). */
static inline u8 PgrfzoneLo(LO *plo) { return ((u8 *)&plo->grfo)[5]; }

extern "C" void func_00147F40(SW *psw)
{
    s32 grfzone = B_002DDF40.field_0x14;
    QW posCamera = B_002DDF40.mat.row[3];
    QW posFocus;
    DLI dli;
    int fActive;

    PO *ppoFocus = PpoSwFocusBase(psw);
    if (ppoFocus != 0) {
        posFocus = PosLoWorld(ppoFocus);
    } else {
        posFocus = posCamera;
    }

    float dposCamera = LaneX(SqrtX(SquaredLength(VectorSub(posCamera, *PposCameraPass(psw)))));
    float dposFocus = LaneX(SqrtX(SquaredLength(VectorSub(posFocus, *PposFocusPass(psw)))));
    if (D_002BD450[0] < dposCamera || D_002BD450[0] < dposFocus || grfzone != *PgrfzonePass(psw)) {
        psw->field_0x39A4 = 0;
        *PgrfzonePass(psw) = grfzone;
        *PposCameraPass(psw) = posCamera;
        *PposFocusPass(psw) = posFocus;
    }

    PushDli(&dli, &psw->dlRoot);
    for (void *proot = PvFirst(&dli); proot != psw->field_0x39A4; proot = PvStep(&dli)) {
        LO *plo = *(LO **)proot;
        DL *pdlNext;
        QW pos;
        float d;
        s64 kind = (s64)(plo->grfo << 8) >> 60;

        switch (kind) {
        case 2:
            fActive = 0;
            RemoveSwRootRaw(psw, proot);
            break;
        case 1:
            fActive = 1;
            RemoveSwRootRaw(psw, proot);
            break;
        case 0:
            if (!(grfzone & PgrfzoneLo(plo))) {
                fActive = 0;
                RetractSwRoot(psw, proot);
            } else {
                pos = PosLoWorld(plo);
                d = LaneX(SqrtX(SquaredLength(VectorSub(pos, posCamera)))) - plo->field_0x38;
                fActive = d < 0.0f;
                if (D_002BD450[0] < __builtin_fabsf(d) - dposCamera) {
                    RetractSwRoot(psw, proot);
                }
            }
            break;
        case 3:
            if (!(grfzone & PgrfzoneLo(plo))) {
                fActive = 0;
            } else {
                pos = PosLoWorld(plo);
                d = LaneX(SqrtX(SquaredLength(VectorSub(pos, posFocus)))) - plo->field_0x38;
                fActive = d < 0.0f;
                if (D_002BD450[0] < __builtin_fabsf(d) - dposFocus) {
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
