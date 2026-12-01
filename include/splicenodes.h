/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The nodes of Splice's garbage-collected heaps, each a GNODE (reference count, pool links, generation: gcnode.h) first, then its
   value. Every module's static initialiser creates the heaps (CreateSlotheapSwAlign) with the node's size; splicesizes.h gives those
   sizes, retail's constants under `__mips__` and the sizeof of the node below on a host, where the pointers are 8 bytes. Each node
   lists every field its readers show, pointers as pointers, so its host size is right. The pair, varb and sidebag are timedcall.h's
   and sidebag.h's; the method and the procedure are here:

   - CMethod, 0x14 bytes, heap B_00452170 (PmethodNew 0x259C18; 0x2560C8 sets the count and links it, 0x256120 unlinks it, CRef_Destruct drops
     the count): RefGetPeopid (0x1FFD98) fills the object at 0x8, the method's function at 0xC and its argument count at 0x10 from an
     option record of grf 1 (eopid.h: set.pfnMethod, load.cArg).
   - CProc, 0x1C bytes, heap B_00452120 (PprocNew clears 0x8, 0x14 and 0x18): RefEvalLambda (0x127068) sets the frame at 0x8
     (CFramePtr_Assign), the formals at 0x14 and the code at 0x18 (PairHandle_Assign), the count of required arguments at 0xC and
     whether the last formal takes the rest at 0x10; CProc_DeletingDestructor releases 0x18, 0x14 and 0x8.

   The frame (heap B_004520F8, 0x28 bytes) is not typed here: its readers show the parent count at 0x8, four parent frames from 0xC,
   the first varb at 0x1C and a visiting flag at 0x20 (PrefFindBinding__6CFrameUii), but no reader shows the word at 0x24, so its
   slot size stays retail's literal. Names after the Sly 1 decompilation's CMethod and CProc (source:sly1-decomp include/splice,
   names only; Sly 2 adds the GNODE and reorders CProc). C and C++. */
#ifndef SLY2_SPLICENODES_H
#define SLY2_SPLICENODES_H
#include "types.h"
#include "gcnode.h"
#include "cref.h"
#include "timedcall.h"
#include "sidebag.h"

struct BASIC;
struct CFrame;

struct CMethod {
    /* 0x00 */ GNODE node;
    /* 0x08 */ struct BASIC *pbasic; /* the object the method runs on */
    /* 0x0C */ void (*pfnMethod)();  /* the option's function (a RefCall function: object, count, arguments) */
    /* 0x10 */ s32 cArg;             /* its argument count */
};

struct CProc {
    /* 0x00 */ GNODE node;
    /* 0x08 */ struct CFrame *pframe;       /* the frame the lambda closes over */
    /* 0x0C */ s32 crefReq;                 /* the formals before the rest marker */
    /* 0x10 */ s32 fVarArg;                 /* 1 when the formals end with the rest marker */
    /* 0x14 */ struct CPair *ppairFormals;
    /* 0x18 */ struct CPair *ppairCode;
};

#if defined(__mips__)
typedef char check_CMethod_size[(sizeof(struct CMethod) == 0x14) ? 1 : -1];
typedef char check_CProc_size[(sizeof(struct CProc) == 0x1C) ? 1 : -1];
typedef char check_CPair_size[(sizeof(struct CPair) == 0x14) ? 1 : -1];
typedef char check_VARB_size[(sizeof(struct VARB) == 0x18) ? 1 : -1];
typedef char check_SIDEBAG_size[(sizeof(struct SIDEBAG) == 0xC) ? 1 : -1];
#endif
#endif
