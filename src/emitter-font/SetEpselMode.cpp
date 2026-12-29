// SPDX-License-Identifier: GPL-3.0-or-later
#include "clock.h"
#include "sly2.h"
#include "epsel.h"
#include "blot.h"
#include "memcard.h"
extern SAVE g_save;
extern "C" void TryAutosave(SAVE *save, int force);
extern "C" void SetWantedBlotState(BLOT *pblot, s32 state);
extern "C" void SetBlotState(BLOT *blot, int state);
extern "C" void SetEpselMode(EPSEL *pepsel, int mode, int sub)
{
    int modeOld = pepsel->mode;
    if (modeOld == mode && pepsel->sub == sub)
        return;
    switch (modeOld) {
    case 0:
        TryAutosave(&g_save, 1);
        break;
    case 4:
    case 6: {
        int episodeNext = pepsel->episodeNext;
        pepsel->episodeNext = -1;
        pepsel->episode = episodeNext;
        break;
    }
    case 2:
        SetEpselHint(pepsel, 0);
        break;
    }
    if (mode == 2) {
        SetEpselHint(pepsel, -1);
        SetEpselHint(pepsel, 0);
    }
    pepsel->labelAppear = -1;
    pepsel->labelVisible = -1;
    pepsel->labelDisappear = -1;
    SetWantedBlotState(pepsel, WANTED_BLOT_HIDDEN);
    SetBlotState(pepsel, BLOT_STATE_HIDDEN);
    pepsel->mode = mode;
    pepsel->sub = sub;
    pepsel->tMode = g_2dded0.tReal;
    int label = LabelFromEpselMode(pepsel);
    if (label != -1) {
        pepsel->Select(label);
    }
}
