/* SPDX-License-Identifier: GPL-3.0-or-later */
/* GADGETLIST, the player's list of gadgets that the menu names (JT::pgadgetlist at 0xF38): BindTextReconTargetName reads its count and its
   entries' string ids; BindTextReconString asks it for the names of the first two (PchzReconName, PchzReconPrompt). Layout from
   BindTextReconTargetName only. C++ only. */
#ifndef SLY2_GADGETLIST_H
#define SLY2_GADGETLIST_H
#include "types.h"

struct GADGETENTRY {
    u8 unknown_0x0[0xF8];
    /* 0xF8 */ s32 stringId;   /* BindTextReconTargetName looks its text up with PchzStringFromId */
};

struct GADGETLIST {
    u8 unknown_0x0[0x74];
    /* 0x74 */ s32 count;      /* BindTextReconTargetName */
    /* 0x78 */ GADGETENTRY *apentry[1];
};
#endif
