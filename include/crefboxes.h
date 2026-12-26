/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The reference-counted boxes behind a CRef's pointer payloads. A CRef_Construct* or CRef_Set*Ptr
   allocates one from a slot heap (PvAllocSlotheapImpl), clears the count, points the CRef's payload at the value and
   increments the count; the value is copied in as one quadword (lq/sq) or four. The count sits after the value.
   Readers: ConstructScriptValueVector, SetScriptValueVector, SetScriptValueVectorByValue (VECTORBOX); ConstructScriptValueQuadratic, SetScriptValueQuadratic
   (CLQBOX); ConstructScriptValueMatrix (MATRIXBOX). C and C++. */
#ifndef SLY2_CREFBOXES_H
#define SLY2_CREFBOXES_H
#include "sly2.h"
#include "cref.h"
#include "lm.h"
#include "smp.h"

struct SLOTHEAP;

/* the data of a CRef of tag Clq: one quadword, its fields not read by anyone yet */
struct CLQ {
    QW value;
};

struct VECTORBOX {
    struct VECTOR vector;
    s32 cref;
};

#ifdef __cplusplus
/* a matrix by its rows, as SetScriptValueMatrix copies it into a MATRIXBOX (the built-ins that call it name this type) */
struct MATRIX {
    QW row[4];
};
#endif
struct MATRIXBOX {
    struct MATRIX4 matrix;
    s32 cref;
};

struct LMBOX {
    struct LM lm;
    s32 cref;
};

struct SMPBOX {
    struct SMP smp;
    s32 cref;
};

struct CLQBOX {
    struct CLQ clq;
    s32 cref;
};

void *PvAllocSlotheapImpl(struct SLOTHEAP *pslotheap);
#endif
