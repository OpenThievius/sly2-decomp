// SPDX-License-Identifier: GPL-3.0-or-later
#include "blot.h"
#include "fbsprite.h"

extern "C" {
s32 FBlotLabelPlaying(BLOT *, s32);
s32 FTaskComplete(TASK *);
void UpdateBlotMovie(BLOT *);
s32 sprintf(char *, const char *, ...);
extern char g_achzJobTaskCount[];
extern const char RO_002A8AA0[];

void JobBlot_Update(JOBBLOT *blot) {
    s32 ctaskComplete = 0;
    s32 ctaskRequiredComplete = 0;
    s32 ctaskActive = 0;
    UpdateBlotMovie(blot);
    for (s32 itask = 0; itask < blot->ctaskRequired; itask++) {
        TASK *task = blot->ataskRequired[itask].ptask;
        if (task != 0) {
            if (task->state == 1) {
                ctaskActive++;
            } else if (FTaskComplete(task) != 0) {
                ctaskComplete++;
                ctaskRequiredComplete++;
            }
        }
    }
    for (s32 itask = 0; itask < blot->ctaskOptional; itask++) {
        TASK *task = blot->ataskOptional[itask].ptask;
        if (task != 0) {
            if (task->state == 1) {
                ctaskActive++;
            } else if (FTaskComplete(task) != 0) {
                ctaskComplete++;
            }
        }
    }
    if (FBlotLabelPlaying(blot, ROOT_SPRITE_LABEL) != 0) {
        sprintf(g_achzJobTaskCount, RO_002A8AA0, ctaskRequiredComplete);
        sprintf(g_achzJobTaskCount + 0x30, RO_002A8AA0, blot->ctaskRequired);
        sprintf(g_achzJobTaskCount + 0x60, RO_002A8AA0, blot->ctaskRequired - ctaskRequiredComplete);
    }
    if (ctaskComplete == blot->ctaskRequired + blot->ctaskOptional || ctaskActive == 0) {
        blot->Hide();
        return;
    }
    if (ctaskActive > 0) {
        blot->Select(-1);
    }
}
}
