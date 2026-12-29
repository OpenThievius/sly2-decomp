// SPDX-License-Identifier: GPL-3.0-or-later
#include "jt.h"
#include "sly.h"
extern "C" int bevy_player_p15_binoc_active(JT *);
struct JOY;
extern "C" s32 FButtonPressedWithin(struct JOY *pjoy, u32 grfbtn, f32 dt);
extern "C" void StopBinoc(struct BINOC *pbinoc);
extern "C" void UpdateBinoc(struct BINOC *binoc);
extern "C" void UpdateJtBinocInput(SLY *psly)
{
    if (bevy_player_p15_binoc_active(psly)) {
        struct BINOC *binoc = (struct BINOC *)psly->PvBinoc();
        if (psly->binocState == 1 && psly->binocPhase == 0) {
            int buttons = (psly->field_0x1D40 == 7) ? 0x410 : 0x4F0;
            if (FButtonPressedWithin(psly->pjoy, buttons, 0.25f))
                StopBinoc(binoc);
        }
        UpdateBinoc(binoc);
    }
}
