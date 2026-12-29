/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "jt.h"

extern "C" {
int FIsPoSwFocusBase(PO *ppo);
struct JTZAP;
int ZapFInvulnerable(JTZAP *pzap, int grftak);
extern PO *g_phubActive;

int FInvulnerableJt(JT *pjt, int grf) {
    if (pjt->binocPhase == 1) return 1;
    if (pjt->jmpState == 0x15) return 1;
    if (g_phubActive != 0 && FIsPoSwFocusBase(g_phubActive)) return 1;
    return ZapFInvulnerable((JTZAP *)pjt->PvZap(), grf);
}
}
