/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "bomb.h"

enum MSGID { MSGID_PRIME = 4 };

/* Message 4's data: the bomb it is about at word 4. */
struct BOMBMSG {
    u8 unknown_0x0[0x4];
    /* 0x4 */ BOMB *pbomb; /* HandleBombMessage */
};

extern "C" void HandleLoMessage(LO *plo, int msgid, void *pv);
void PrimeBomb(BOMB *pbomb, float t);

void HandleBombMessage(BOMB *pbomb, MSGID msgid, void *pv)
{
    HandleLoMessage(pbomb, msgid, pv);
    if (msgid == MSGID_PRIME) {
        BOMB *pbombMsg = ((BOMBMSG *)pv)->pbomb;
        if (pbombMsg == pbomb && pbombMsg->field_0x150 == 0) {
            PrimeBomb(pbombMsg, 0.0f);
        }
    }
}
