/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The sorted lists of the exception runtime's frame tables: func_0023F3D8 sorts one by key and func_0023F2D8 merges one into another.
   C and C++. */
#ifndef SLY2_SORTLIST_H
#define SLY2_SORTLIST_H
#include "types.h"

typedef struct SortItem {
    s32 field_0x0;
    s32 field_0x4;
    /* 0x8 */ s32 key;
} SortItem;

typedef struct SortList {
    /* 0x0 */ SortItem **items;
    /* 0x4 */ u32 count;
} SortList;
#endif
