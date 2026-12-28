#include "sw.h"
#include "types.h"
#include "blot.h"
extern SW g_sw;
extern "C" void AppendDlEntry(DL *pdl, void *pv);
extern "C" void RemoveDlEntry(DL *pdl, void *pv);
extern "C" {
struct DL;
struct DL;
int FFindDlEntry(DL *pdl, void *pv);
struct DL;

// Changes the blot's modal state and keeps the modal list in step.
void SetBlotModal(BLOT *blot, s32 state) {
    s32 previous = blot->field_0xA8;

    if (previous != state) {
        if ((previous == BLOT_MODAL_LISTED) && (FFindDlEntry(&g_sw.dlBlotModal, blot) != 0)) {
            RemoveDlEntry(&g_sw.dlBlotModal, blot);
        }
        blot->field_0xA8 = state;
        if ((state == BLOT_MODAL_LISTED) && (FFindDlEntry(&g_sw.dlBlotModal, blot) == 0)) {
            AppendDlEntry(&g_sw.dlBlotModal, blot);
        }
    }
}
}
