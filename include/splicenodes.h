/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The nodes of Splice's garbage-collected heaps, each a GNODE (reference count, pool links, generation: gcnode.h) first, then its
   value. Every module's static initialiser creates the heaps (CreateSlotheapSwAlign) with the node's size; splicesizes.h gives those
   sizes, retail's constants under `__mips__` and the sizeof of the node below on a host, where the pointers are 8 bytes. Each node
   lists every field its readers show, pointers as pointers, so its host size is right. The pair, varb and sidebag are timedcall.h's
   and sidebag.h's; the method, the frame and the procedure are here:

   - CMethod, 0x14 bytes, heap g_slotheapMethod (PmethodNew 0x259C18; 0x2560C8 sets the count and links it, 0x256120 unlinks it, CRef_Destruct drops
     the count): RefGetPeopid (0x1FFD98) fills the object at 0x8, the method's function at 0xC and its argument count at 0x10 from an
     option record of grf 1 (eopid.h: set.pfnMethod, load.cArg).
   - CProc, 0x1C bytes, heap g_slotheapProc (PprocNew clears 0x8, 0x14 and 0x18): RefEvalLambda (0x127068) sets the frame at 0x8
     (CFramePtr_Assign), the formals at 0x14 and the code at 0x18 (PairHandle_Assign), the count of required arguments at 0xC and
     whether the last formal takes the rest at 0x10; CProc_DeletingDestructor releases 0x18, 0x14 and 0x8.

   - CFrame, 0x28 bytes, heap g_slotheapFrame (PframeNew 0x256DD0: InitFrameNode sets the count and links it, then it clears the four parents
     and the first varb; the slot comes zeroed from PvAllocSlotheapImpl's memset, so the count of parents and the two flags start at 0).
     CFrame_AddParent (0x127B40) bumps the count of parents at 0x8 and assigns the parent at 0xC + 4 * count, CFrame_RemoveParent
     (0x127B70) and PframeClone (0x127E90) walk them; CFrame_RefAddBinding (0x127C00) pushes a varb on the list at 0x1C, which
     PrefFindBinding__6CFrameUii (0x127DB8) searches before the parents, with the flag at 0x20 set while it is on the frame so a cycle of
     parents is not searched twice. RunSpliceBlockEntry (0x1FFA70) sets the word at 0x24 to 1 on the frame it makes for a splice
     block's entry (after RelinkFrameNode makes that frame a collector root), and RefOpFindCallerBinding (a bif) climbs from a one-parent frame
     through first parents until it finds a frame with 0x24 set, then looks the symbol up from that frame's first parent: 0x24 marks the
     top frame of a block entry, a word read and written as one (no other reader: every function that calls a frame function, and
     every function of the Splice ranges, was searched for an access at 0x24). CFrame_DeletingDestructor (0x257078) releases the varb
     at 0x1C and the four parents. The collector (bevy_splice_eval_reset) marks the varbs from 0x1C and the parents from 0xC.

   Names after the Sly 1 decompilation's CMethod and CProc (source:sly1-decomp include/splice,
   names only; Sly 2 adds the GNODE and reorders CProc; CFrame's field names are ours). C and C++. */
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

struct CFrame {
    /* 0x00 */ GNODE node;                        /* bit 15 of the link word (RelinkFrameNode): a collector root */
    /* 0x08 */ s32 cpframeParent;                 /* the parents in use */
    /* 0x0C */ struct CFrame *apframeParent[4];   /* counted pointers (CFramePtr_Assign) */
    /* 0x1C */ struct VARB *pvarb;                /* the first binding, a counted pointer (VarbPtr_Assign) */
    /* 0x20 */ s32 fVisiting;                     /* set while PrefFindBinding searches this frame */
    /* 0x24 */ s32 fBlockEntry;                   /* the top frame of a splice block entry (RunSpliceBlockEntry; RefOpFindCallerBinding) */
#ifdef __cplusplus
    CRef RefSetBinding(unsigned int symid, CRef *pref);
    CRef *PrefFindBinding(unsigned int symid, int fRecurse);
    int FFindBinding(unsigned int symid, int fRecurse, CRef *pref);
#endif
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
typedef char check_CFrame_size[(sizeof(struct CFrame) == 0x28) ? 1 : -1];
typedef char check_CFrame_pvarb[((unsigned int)&((struct CFrame *)0)->pvarb == 0x1C) ? 1 : -1];
typedef char check_CFrame_fBlockEntry[((unsigned int)&((struct CFrame *)0)->fBlockEntry == 0x24) ? 1 : -1];
typedef char check_CPair_size[(sizeof(struct CPair) == 0x14) ? 1 : -1];
typedef char check_VARB_size[(sizeof(struct VARB) == 0x18) ? 1 : -1];
typedef char check_SIDEBAG_size[(sizeof(struct SIDEBAG) == 0xC) ? 1 : -1];
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void bevy_splice_frame_set_parent(CFrame *pframe, CFrame *pparent);
}
#endif

#endif
