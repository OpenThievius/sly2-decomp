// SPDX-License-Identifier: GPL-3.0-or-later
#include "murray.h"
struct JOY;
extern "C" s32 FButtonPressedWithin(struct JOY *pjoy, u32 grfbtn, f32 dt);
extern "C" void StopBinoc(BINOC *pbinoc);
extern "C" void UpdateBinoc(BINOC *binoc);
extern "C" s32 bevy_player_p15_binoc_active(JT *pjt);

extern "C" void UpdateMurrayBinoc(MURRAY *pmurray) {
    if (bevy_player_p15_binoc_active(pmurray)) {
        BINOC *pbinoc = (BINOC *)pmurray->PvBinoc();
        if (pmurray->binocState == 1 && pmurray->binocPhase == 0 &&
            FButtonPressedWithin(pmurray->pjoy, 0x4F0, 0.25f)) {
            StopBinoc(pbinoc);
        }
        UpdateBinoc(pbinoc);
    }
}
