// SPDX-License-Identifier: GPL-3.0-or-later
#include "bentley.h"
#include "joy.h"
/* the binoculars (binoc.h); this file only passes their address on */
struct BINOC;
extern "C" {
s32 FButtonPressedWithin(struct JOY *pjoy, u32 grfbtn, f32 dt);
void StopBinoc(BINOC *);
void UpdateBinoc(BINOC *);
struct JT;
s32 bevy_player_p15_binoc_active(JT *pjt);

void UpdateBentleyBinoc(BENTLEY *pbentley) {
    if (bevy_player_p15_binoc_active(pbentley) != 0) {
        BINOC *pbinoc = (BINOC *)pbentley->PvBinoc();
        if (pbentley->binocState == 1 && pbentley->binocPhase == 0 && FButtonPressedWithin(pbentley->pjoy, 0x4F0, 0.25f) != 0) {
            StopBinoc(pbinoc);
        }
        UpdateBinoc(pbinoc);
    }
}

}
