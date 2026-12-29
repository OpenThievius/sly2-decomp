/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The sorted lists of the exception runtime's frame tables: end_fde_sort sorts one by key and fde_merge merges one into another.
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
