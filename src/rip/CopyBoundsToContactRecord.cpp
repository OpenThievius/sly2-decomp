// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "sly2.h"
extern SW B_003DD490;

/* the bounds of a contact record, copied by quadwords (the first words of oxa.h's OXA) */
struct CONTACTBOUNDS { QW min; QW max; QW center; float radius; };

/* an effect owner (rip.h's RIPG): its contact record and the bounds MoveEffectsAndBounds computed */
struct BOUNDEDOWNER {
    u8 unknown_0x0[0xEC];
    /* 0xEC */ CONTACTBOUNDS *contacts;
    u8 unknown_0xF0[0x80];
    /* 0x170 */ QW boundsMin;
    /* 0x180 */ QW boundsMax;
    /* 0x190 */ QW boundsCenter;
    /* 0x1A0 */ float boundsRadius;
};
extern "C" {
void func_001F4BA8(void *);
}

/* Copies the owner's bounds into its contact record and marks the world's axis lists out of order. */
extern "C" void CopyBoundsToContactRecord(BOUNDEDOWNER *owner)
{
    owner->contacts->min = owner->boundsMin;
    owner->contacts->max = owner->boundsMax;
    owner->contacts->center = owner->boundsCenter;
    owner->contacts->radius = owner->boundsRadius;
    B_003DD490.fAaoxDirty = 1;
    func_001F4BA8(owner);
}
