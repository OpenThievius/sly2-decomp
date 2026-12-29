/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "bentleyview.h"

struct PO;
struct JT;
struct SO;
s32 FIsPoSwFocusBase(struct PO *ppo);
unsigned GrfbtnJtGadget(struct JT *pjt, int gadget);
void func_00141E70(void);
void ShowAloGlob(struct SO *pso, int oid);
void HideAloGlob(struct SO *pso, s32 oid);

void UpdateBentleyGadgetGlob(struct BENTLEYVIEW *pbentley) {
    func_00141E70();
    if ((FIsPoSwFocusBase((struct PO *)pbentley) != 0) && (GrfbtnJtGadget((struct JT *)pbentley, 0xC) != 0)) {
        ShowAloGlob((struct SO *)pbentley, 0x24D);
        return;
    }
    HideAloGlob((struct SO *)pbentley, 0x24D);
}
