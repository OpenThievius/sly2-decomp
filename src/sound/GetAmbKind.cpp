// SPDX-License-Identifier: GPL-3.0-or-later
#include "amb.h"
#include "sndsystem.h"

extern "C" SNDSYSTEM g_sndsystem;

extern "C" int GetAmbKind(AMB *pamb)
{
    s32 *pkind = PsndbankFromImap(&g_sndsystem, pamb->sfxid);
    int kind = -1;
    if (pkind)
        kind = *pkind;
    return kind;
}
