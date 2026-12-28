// SPDX-License-Identifier: GPL-3.0-or-later
#include "lookrig.h"
extern "C" {
void DemoteAsegaXfAct(s32 key, void *pjt, void *powner);

void HandleLookRigMessage(LOOKRIG *plookrig, s32 msgid, s32 *pv) {
    if (msgid == 9 && ((void **)pv)[0] == plookrig->phandle) {
        switch (pv[2]) {
        case 0x16E: {
            JT *pjt = plookrig->pjt;
            DemoteAsegaXfAct(pv[0], pjt, pjt->field_0x10B8);
            plookrig->fSnap = 1;
            break;
        }
        case 0x242:
            plookrig->field_0xC = 1;
            break;
        }
    }
}

}
