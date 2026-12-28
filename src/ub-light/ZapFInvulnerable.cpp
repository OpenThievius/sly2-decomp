// SPDX-License-Identifier: GPL-3.0-or-later
#include "jtzap.h"
#include "sw.h"

extern int g_2e1e00;
extern SW B_003DD490;
extern "C" int FSwHandsOff(SW *);

/* Whether a hit of kind grftak does nothing: the player's flag, the zap state it is in, a flash, or a stage that has taken the hands off */
extern "C" int ZapFInvulnerable(JTZAP *pzap, int grftak)
{
    if (pzap->pjt->fInvulnerable != 0)
        return 1;
    if (grftak == 0x2000 || grftak == 0x4000) {
        switch (pzap->pjt->zapState) {
        case 3:
        case 5:
        case 10:
        case 11:
            return 1;
        case -1:
            switch (pzap->pjt->attachKind) {
            case 1:
            case 2:
            case 5:
            case 6:
            case 9:
                return 0;
            case -1:
                switch (pzap->pjt->jmpState) {
                case -1:
                    break;
                case 8 ... 17:
                    if (grftak == 0x4000)
                        return 1;
                    break;
                }
                return 0;
            default:
                return 1;
            }
        default:
            return 0;
        }
    }
    if (pzap->state != -1 || pzap->flash == 1 || (g_2e1e00 & 1) || FSwHandsOff(&B_003DD490))
        return 1;
    return 0;
}
