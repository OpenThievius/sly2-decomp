/* SPDX-License-Identifier: GPL-3.0-or-later */
/* RENDER_RECORD: one entry of the list SortRenderRecords sorts into its 26 buckets; func_00157A50 and func_00157A98 compare two of
   the same bucket by depth. */
#ifndef SLY2_RENDERRECORD_H
#define SLY2_RENDERRECORD_H
#include "types.h"

struct RENDER_RECORD {
    /* 0x0 */ s32 bucket;
    /* 0x4 */ f32 depth;
    /* 0x8 */ s32 field_0x8;
    /* 0xC */ s32 field_0xC;
};
#endif
