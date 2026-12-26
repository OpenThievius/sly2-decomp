/* SPDX-License-Identifier: GPL-3.0-or-later */
/* LEAD, where an actor will be some seconds from now: what JT::PredictLead (jt.h, slot 96) fills for the goals that leap at it. PredictLoLead
   (0x143220) writes every field from the actor's level velocity; PredictSlyLead and PredictMurrayLead change it by state. C and C++. */
#ifndef SLY2_LEAD_H
#define SLY2_LEAD_H
#include "types.h"

struct LEAD {
    /* 0x00 */ s32 kind;           /* 0: nothing better than the straight line; PredictSlyLead and PredictMurrayLead set 1 by state */
    /* 0x04 */ f32 radiusA;        /* PredictLoLead sets 150.0, PredictMurrayLead 200.0 */
    /* 0x08 */ f32 radiusB;        /* PredictLoLead sets 75.0 */
    u8 unknown_0xC[0x4];
    /* 0x10 */ QW posPredicted;
    /* 0x20 */ QW velocityHorizontal;
};

#if defined(__mips__)
typedef char check_LEAD_size[(sizeof(struct LEAD) == 0x30) ? 1 : -1];
#endif
#endif
