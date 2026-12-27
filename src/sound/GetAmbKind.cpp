// SPDX-License-Identifier: GPL-3.0-or-later
#include "amb.h"
#include "sndsystem.h"

extern "C" SNDSYSTEM B_003DD040;
extern "C" s32 *func_001FD028(SNDSYSTEM *, s32);

extern "C" int GetAmbKind(AMB *pamb)
{
    s32 *pkind = func_001FD028(&B_003DD040, pamb->sfxid);
    int kind = -1;
    if (pkind)
        kind = *pkind;
    return kind;
}
