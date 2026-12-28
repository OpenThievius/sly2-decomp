// SPDX-License-Identifier: GPL-3.0-or-later
#include "amb.h"

extern "C" {
AMB *InitAmb(AMB *pamb, s32 sfxid);
void *PvAllocAmb(u32 cb);

AMB *NewEmitter(s32 sfxid)
{
    return InitAmb((AMB *)PvAllocAmb(sizeof(AMB)), sfxid);
}
}
