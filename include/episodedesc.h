/* SPDX-License-Identifier: GPL-3.0-or-later */
/* EPISODEDESC, the record of an episode's level (0x40 bytes, g_alevelidEpisode is the table): PdescFromEpisode looks one up, AddBootQueueLevel queues
   one (BOOTENTRY::plevel), and RequestTransition loads it. A record whose words at 0x4 and 0x3C are equal stands for no level. C and C++. */
#ifndef SLY2_EPISODEDESC_H
#define SLY2_EPISODEDESC_H
#include "types.h"
struct EPISODEDESC {
    u8 unknown_0x0[0x4];
    /* 0x04 */ s32 field_0x4;  /* PdescFromEpisode, AddBootQueueLevel */
    u8 unknown_0x8[0x34];
    /* 0x3C */ s32 field_0x3C; /* the same two */
};
typedef char check_EPISODEDESC_size[(sizeof(struct EPISODEDESC) == 0x40) ? 1 : -1];
#endif
