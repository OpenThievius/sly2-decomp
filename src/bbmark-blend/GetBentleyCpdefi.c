/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "bentleyview.h"
#include "clock.h"

struct JT;

void GetJtCpdefi(struct JT *pjt, struct CPDEFI *pcpdefi);
void GetJtPipeCpdefi(struct JTPIPE *ppipe, struct PIPEMOTION *pmotion);

void GetBentleyCpdefi(struct BENTLEYVIEW *pbentley, s32 *pgrf) {
    s32 stateBefore;
    s32 stateAfter;

    stateBefore = pbentley->state;
    if (stateBefore != 0) {
        if ((stateBefore != 9) && (pbentley->field_0x4CC != 0)) {
            pbentley->field_0x1080 = (f32) g_2dded0.t;
        }
    }
    GetJtCpdefi((struct JT *)pbentley, pgrf);
    stateAfter = pbentley->state;
    switch (stateAfter) {
    case 13:
        GetJtPipeCpdefi(pbentley->pipe, pgrf);
        return;
    case 5:
        *pgrf |= 1;
        return;
    }
}
