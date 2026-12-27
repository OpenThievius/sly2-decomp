/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "bentleyview.h"

struct PO;
struct JT;
struct SO;
s32 FIsPoSwFocusBase(struct PO *ppo);
unsigned GrfbtnJtGadget(struct JT *pjt, int gadget);
void func_00141E70(void);
void func_001F6978(struct SO *pso, int oid);
void func_001F69F8(struct SO *pso, s32 oid);

void UpdateBentleyGadgetGlob(struct BENTLEYVIEW *pbentley) {
    func_00141E70();
    if ((FIsPoSwFocusBase((struct PO *)pbentley) != 0) && (GrfbtnJtGadget((struct JT *)pbentley, 0xC) != 0)) {
        func_001F6978((struct SO *)pbentley, 0x24D);
        return;
    }
    func_001F69F8((struct SO *)pbentley, 0x24D);
}
