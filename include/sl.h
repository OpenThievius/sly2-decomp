/* SPDX-License-Identifier: GPL-3.0-or-later */
/* A singly linked list header as AppendSlEntry (0x11A070) reads it: first and last entry, and the offset of the link word inside
   an entry. Users: Vector_Init, AttachListCursor (both append a cursor to one). C and C++. */
#ifndef SLY2_SL_H
#define SLY2_SL_H
#include "types.h"
typedef struct SL {
    void *pvFirst;
    void *pvLast;
    s32 ibSle;
} SL;

/* a walk over an SL that survives a removal: the walker pushes it on the list g_2dd2f8 starts, and RemoveSlEntry moves the cursor of every
   one that stands on the link it takes out (UpdateCodes) */
typedef struct SLI {
    SL *psl;
    void **ppvCur;        /* the link that points at the next entry */
    s32 ibSle;
    struct SLI *psliNext; /* the walk pushed before this one */
} SLI;
#endif
