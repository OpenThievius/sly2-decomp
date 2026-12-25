// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "joy.h"
#include "clock.h"

#define CODE_JUDGE_DELAY 1.0f // how long after the last button change the codes are judged, in seconds

/* a button code: the button words to enter in order, and how many of them have been */
struct CODE { int *sequence; int length; u8 unknown_0x8[8]; int entered; int field_0x14; CODE *next; };
struct CODELIST { CODE *first; u8 unknown_0x4[0xC - 4]; float judgeTime; };
extern JOY B_002DFC00;
extern int B_003DA0B8;

// Advances every button code by the main controller's new buttons: a wrong button starts a code over.
void _MatchCodes__FP3JOYUs(CODELIST *codes, JOY *joy, unsigned short previousButtons)
{
    if (joy != &B_002DFC00)
        return;
    if (previousButtons == joy->grfbtnLatest || joy->grfbtnLatest == 0 || B_003DA0B8 == 0)
        return;
    for (CODE *code = codes->first; code != 0; code = code->next) {
        int entered = code->entered;
        int complete = entered >= code->length;
        if (!complete) {
            if (code->sequence[entered] == joy->grfbtnLatest) code->entered = entered + 1; else code->entered = 0;
        }
    }
    codes->judgeTime = g_2dded0.tReal + CODE_JUDGE_DELAY;
}
