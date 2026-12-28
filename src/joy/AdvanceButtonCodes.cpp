// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "joy.h"
#include "buttoncode.h"
#include "clock.h"

#define CODE_JUDGE_DELAY 1.0f // how long after the last button change the codes are judged, in seconds

extern JOY B_002DFC00;
extern int B_003DA0B8;

// Advances every button code by the main controller's new buttons: a wrong button starts a code over.
extern "C" void AdvanceButtonCodes(CODELIST *codes, JOY *joy, unsigned short previousButtons)
{
    if (joy != &B_002DFC00)
        return;
    if (previousButtons == joy->grfbtnLatest || joy->grfbtnLatest == 0 || B_003DA0B8 == 0)
        return;
    for (CODE *code = (CODE *)codes->pvFirst; code != 0; code = code->next) {
        int igrfMatched = code->igrfMatched;
        int fComplete = igrfMatched >= code->cgrfSequence;
        if (!fComplete) {
            if (code->agrfSequence[igrfMatched] == joy->grfbtnLatest)
                code->igrfMatched = igrfMatched + 1;
            else
                code->igrfMatched = 0;
        }
    }
    codes->tJudge = g_2dded0.tReal + CODE_JUDGE_DELAY;
}
