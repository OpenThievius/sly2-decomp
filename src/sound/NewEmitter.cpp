// SPDX-License-Identifier: GPL-3.0-or-later
#include "amb.h"

extern "C" {
AMB *InitAmb(AMB *pamb, s32 sfxid);
AMB *PvAllocAmb(u32 cb);

AMB *NewEmitter(s32 sfxid)
{
    return InitAmb(PvAllocAmb(sizeof(AMB)), sfxid);
}
}
