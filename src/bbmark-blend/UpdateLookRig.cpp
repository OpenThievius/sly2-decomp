#include "lookrig.h"
#include "joy.h"
extern "C" {
s32 FAsegaGone(ASEGA *asega);
s32 GrfbtnVjoyPressedWithin(JOY *pjoy, u32 grfbtn, f32 dtWithin);
void ClearVjoyPresses(JOY *, int);
void SetLookRigState(LOOKRIG *, int);
}
extern "C" void UpdateLookRig(LOOKRIG *prig, int mode)
{
    if (prig->phandle != 0 && FAsegaGone((ASEGA *)prig->phandle) != 0)
        SetLookRigState(prig, -1);
    if (mode != prig->state && prig->state != -1)
        SetLookRigState(prig, mode);
    if (mode != -1 && (prig->state == -1 || prig->field_0xC != 0)) {
        if (GrfbtnVjoyPressedWithin(prig->pjt->pjoy, 0x80, 0.1f) != 0 &&
            prig->pjt->FCanUseGadget(2) != 0) {
            ClearVjoyPresses(prig->pjt->pjoy, 0x80);
            SetLookRigState(prig, -1);
            SetLookRigState(prig, mode);
        }
    }
    if ((prig->pjt->pjoy->grfbtn & JOYBTN_Square) == 0)
        prig->fReleased = 1;
}
