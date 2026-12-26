// SPDX-License-Identifier: GPL-3.0-or-later
#include "guard.h"
#include "asegmsg.h"


extern "C" {
void HandleLoMessage(JUMPER *, int, ASEGMSG *);
void SetJumperState(JUMPER *, int);

void HandleJumperMessage(JUMPER *pjumper, int msgid, ASEGMSG *pmessage) {
    if ((msgid == 9) && (pmessage->event == 0x22)) {
        SetJumperState(pjumper, 1);
    }
    HandleLoMessage(pjumper, msgid, pmessage);
}

}
