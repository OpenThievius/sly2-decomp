// SPDX-License-Identifier: GPL-3.0-or-later
// DMAS, the DMA tag buffer builder (dmas.h): its storage, the tags it opens and closes, and StartupDma, which keeps the DMA channels.
// Tag and channel names: source:sly1-decomp packet_writer.
// Retail 0X157200-0X1578F8: one source file, its end from the constructor list (config/us/whole_files.tsv).
#include "splicesizes.h"
#include "types.h"
#include "sly2.h"
#include "dmas.h"
#include "ee.h"
#include "include_asm.h"
#include "dmachans.h"

#define STATIC_INIT_PRIORITY 0xFFFF // the priority g++ gives static constructors without one
#define QUADWORD_BYTES 0x10
#define BYTES_TO_QUADWORDS_SHIFT 4

// The channel numbers sceDmaGetChan takes.
enum DmaChannelIndex {
    DMA_CHANNEL_VIF0 = 0,
    DMA_CHANNEL_VIF1 = 1,
    DMA_CHANNEL_GIF = 2,
    DMA_CHANNEL_FROM_SPR = 8,
    DMA_CHANNEL_TO_SPR = 9
};

// A DMA tag's kind, with its quadword count in the low bits and its address in the upper word.
#define DMA_TAG_CNT 0x10000000UL  // the data follows the tag
#define DMA_TAG_REFS 0x40000000UL // the data is at the tag's address
#define DMA_TAG_CALL 0x50000000UL // the tag's address holds a chain that ends in a RET tag
#define DMA_TAG_RET 0x60000000    // back after the CALL tag
#define DMA_TAG_END 0x70000000    // the chain ends here

extern "C" {
DMACHANNEL *sceDmaGetChan(s32);
s32 sceDmaReset(s32);
s32 sceGsResetPath();

void StartupDma__Fv(void) {
    sceDmaReset(1);
    sceGsResetPath();
    B_002DE590 = sceDmaGetChan(DMA_CHANNEL_VIF0);
    g_2de594 = sceDmaGetChan(DMA_CHANNEL_VIF1);
    g_2de598 = sceDmaGetChan(DMA_CHANNEL_GIF);
    g_2de59c = sceDmaGetChan(DMA_CHANNEL_FROM_SPR);
    g_2de5a0 = sceDmaGetChan(DMA_CHANNEL_TO_SPR);
}
}

extern "C" void Clear__4DMAS_157278(DMAS *);

/* retail writes fPad, fEndPrim, then the vtable pointer (D_002CE488), then clears; the compiler's own constructor is this one */
DMAS::DMAS() {
    fPad = 0;
    fEndPrim = 0;
    Clear__4DMAS_157278(this);
}

// 0x1572B8 DMAS::Clear: forgets the buffer without freeing it.
extern "C" void Clear__4DMAS(DMAS *dmas)
{
    dmas->pbMax = 0;
    dmas->pbBase = 0;
    dmas->pbCnt = 0;
    dmas->pbCur = 0;
}

// Back to the start of the buffer, no tag open.
extern "C" void Reset__4DMAS(DMAS *dmas) {
    dmas->pbCnt = 0;
    dmas->pbCur = dmas->pbBase;
}

void *PvAllocStackImpl__Fi(void *, int);

// Takes the buffer from the stack allocator.
void AllocStack__4DMASi(DMAS *dmas, int quadwordCount)
{
    int request[4]; // an ALLOCREQ: the size, then the alignment
    int size;
    u8 *block;
    size = quadwordCount << BYTES_TO_QUADWORDS_SHIFT;
    request[0] = size;
    request[1] = QUADWORD_BYTES;
    block = (u8 *)PvAllocStackImpl__Fi(request, quadwordCount);
    dmas->pbCur = block;
    dmas->pbMax = block + size;
    dmas->pbBase = block;
}

// Uses the caller's memory as the buffer.
extern "C" void AllocStatic__4DMASiP2QW(DMAS *dmas, s32 quadwordCount, QW *memory) {
    dmas->pbBase = (u8 *)memory;
    dmas->pbCur = (u8 *)memory;
    dmas->pbMax = (u8 *)memory + (quadwordCount * QUADWORD_BYTES);
}

extern "C" {
void Clear__4DMAS_157348(DMAS *);

void EndDmaCnt__4DMAS_157348(DMAS *);

void func_001574A0_157348(DMAS *);

// Closes the open tag, hands the finished buffer to the caller and forgets it.
void Detach__4DMASPiPP2QW(DMAS *dmas, u32 *quadwordCount, QW **quadwords) {
    EndDmaCnt__4DMAS_157348(dmas);
    func_001574A0_157348(dmas);
    if (quadwordCount != 0) {
        *quadwordCount = (u32)(dmas->pbCur - dmas->pbBase) >> BYTES_TO_QUADWORDS_SHIFT;
    }
    if (quadwords != 0) {
        *quadwords = (QW *)dmas->pbBase;
    }
    Clear__4DMAS_157348(dmas);
}
}

extern char g_2dd590[];

extern "C" void DMAS_DetachCopy_1573C0(DMAS *, char *, int *, void **, void **);

extern "C" void DMAS_DetachCopyPermanent(DMAS *dmas, int *quadwordCount, void **quadwords, void **copy)
{
    DMAS_DetachCopy_1573C0(dmas, g_2dd590, quadwordCount, quadwords, copy);
}

extern "C" void EndDmaCnt__4DMAS_1573F8(DMAS *);

extern "C" void func_001574A0_1573F8(DMAS *);

extern "C" void Clear__4DMAS_1573F8(DMAS *);

extern "C" void *PvAllocCopyImpl(void *, int, void *, int);

// Detach, with a copy of the finished buffer in the given allocator's memory.
void DMAS_DetachCopy(DMAS *dmas, void *allocator, int *quadwordCount, void **quadwords, void **copy)
{
    EndDmaCnt__4DMAS_1573F8(dmas);
    func_001574A0_1573F8(dmas);
    unsigned count = (unsigned)(dmas->pbCur - dmas->pbBase) >> BYTES_TO_QUADWORDS_SHIFT;
    if (quadwordCount) *quadwordCount = count;
    if (quadwords) *quadwords = dmas->pbBase;
    if (copy) *copy = PvAllocCopyImpl(allocator, count << BYTES_TO_QUADWORDS_SHIFT, dmas->pbBase, 4);
    Clear__4DMAS_1573F8(dmas);
}

// Does nothing; Detach and DetachCopy call it on a finished buffer.
extern "C" void func_001574A0(void *) {
}

INCLUDE_ASM(0X1574A8);

// Opens a cnt tag at the cursor: its data follows it, and EndDmaCnt fills in the count.
static inline void OpenCountTag(DMAS *dmas)
{
    u64 *tag = dmas->pdwCur;
    dmas->pdwCur = tag + 2;
    dmas->pbCnt = (u8 *)tag;
    tag[0] = DMA_TAG_CNT;
    ((u64 *)dmas->pbCnt)[1] = 0;
}

extern "C" void EndDmaCnt__4DMAS_1574B8(DMAS *);

extern "C" void AddDmaCnt__4DMAS(DMAS *dmas) {
    EndDmaCnt__4DMAS_1574B8(dmas);
    OpenCountTag(dmas);
}

extern "C" void EndDmaCnt__4DMAS_157500(DMAS *);

// Adds a refs tag: quadwordCount quadwords taken from data. An open cnt tag is closed first and a fresh one opened after.
extern "C" void AddDmaRefs__4DMASiP2QW(DMAS *dmas, int quadwordCount, QW *data)
{
    int tagWasOpen = 0;
    if (dmas->pbCnt) {
        EndDmaCnt__4DMAS_157500(dmas);
        tagWasOpen = 1;
    }
    u64 *tag = dmas->pdwCur;
    dmas->pdwCur = tag + 2;
    tag[0] = ((u64)(s64)quadwordCount | DMA_TAG_REFS) | ((s64)DMA_ADDRESS(data) << 32);
    tag[1] = 0;
    if (tagWasOpen)
        OpenCountTag(dmas);
}

extern "C" void EndDmaCnt__4DMAS_157598(DMAS *);

// Adds a call tag to the chain at the given address, closing and reopening a cnt tag as AddDmaRefs does.
extern "C" void AddDmaCall__4DMASP2QW(DMAS *dmas, QW *chain)
{
    int tagWasOpen = 0;
    if (dmas->pbCnt) {
        EndDmaCnt__4DMAS_157598(dmas);
        tagWasOpen = 1;
    }
    u64 *tag = dmas->pdwCur;
    dmas->pdwCur = tag + 2;
    tag[0] = ((s64)DMA_ADDRESS(chain) << 32) | DMA_TAG_CALL;
    tag[1] = 0;
    if (tagWasOpen)
        OpenCountTag(dmas);
}

extern "C" {
struct DMATAG {
    s64 low;
    s64 high;
};

s32 EndDmaCnt__4DMAS_157620(DMAS *);

// Closes the open tag and adds a ret tag: the end of a called chain.
void AddDmaRet__4DMAS(DMAS *dmas) {
    DMATAG *tag;

    EndDmaCnt__4DMAS_157620(dmas);
    tag = (DMATAG *)dmas->pbCur;
    dmas->pbCur = (u8 *)(tag + 1);
    tag->low = DMA_TAG_RET;
    tag->high = 0;
}
}

extern "C" void CopyAqw__FPvT0i_157660(void *, QW *, s32);

// Copies quadwords into the buffer.
extern "C" void AddDmaBulk__4DMASiP2QW(DMAS *dmas, s32 quadwordCount, QW *source) {
    CopyAqw__FPvT0i_157660(dmas->pbCur, source, quadwordCount);
    dmas->pbCur = dmas->pbCur + (quadwordCount * QUADWORD_BYTES);
}

extern "C" {
s32 EndDmaCnt__4DMAS_1576B0(DMAS *);

// Closes the open tag and adds an end tag: the end of the whole chain.
void AddDmaEnd__4DMAS(DMAS *dmas) {
    DMATAG *tag;

    EndDmaCnt__4DMAS_1576B0(dmas);
    tag = (DMATAG *)dmas->pbCur;
    dmas->pbCur = (u8 *)(tag + 1);
    tag->low = DMA_TAG_END;
    tag->high = 0;
}
}

// Closes the open cnt tag: pads the cursor to a quadword (or ends the open primitive) and writes the count into the tag.
void EndDmaCnt__4DMAS(DMAS *dmas)
{
    if (dmas->fPad) {
        u32 *cursor = dmas->pwCur;
        if ((uptr)cursor & 0xF) {
            *cursor = 0;
            while ((uptr)++cursor & 0xF)
                *cursor = 0;
        }
        dmas->pwCur = cursor;
    } else if (dmas->fEndPrim) {
        dmas->EndPrim(0);
    }
    u32 *openTag = (u32 *)dmas->pbCnt;
    if (openTag) {
        *openTag = *openTag | (u32)((((sptr)dmas->pbCur - (sptr)openTag) >> BYTES_TO_QUADWORDS_SHIFT) - 1);
        dmas->pbCnt = 0;
    }
}

// Does nothing: DMAS's own EndPrim, which GIFS overrides.
extern "C" void func_00157798(void) {
}

extern "C" {
s32 CreateSlotheapSwAlign(s32 *, s32, s32, s32);
extern s32 B_002DD2E0;
extern s32 B_002DD2E4;
extern s32 B_002DD2E8;
extern s32 B_002DD2EC;
extern s32 B_002DD2F0;
extern s32 B_002DD2F4;
extern s32 B_004520A8;
extern s32 B_004520D0;
extern s32 B_004520F8;
extern s32 B_00452120;
extern s32 B_00452148;
extern s32 B_00452170;

// The static initializer: counts this module in as a user of each script node heap; the first user creates the heap.
void StaticInitSlotheaps_1577a0(s32 initialize, s32 priority) {
    if ((priority == STATIC_INIT_PRIORITY) && (initialize != 0)) {
        if (++B_002DD2E0 == 1) {
            CreateSlotheapSwAlign(&B_004520A8, PAIR_SIZE, 0x2000, 0x10);
        }
        if (++B_002DD2E4 == 1) {
            CreateSlotheapSwAlign(&B_004520D0, VARB_SIZE, 0x800, 0x10);
        }
        if (++B_002DD2E8 == 1) {
            CreateSlotheapSwAlign(&B_004520F8, FRAME_SIZE, 0x200, 0x10);
        }
        if (++B_002DD2EC == 1) {
            CreateSlotheapSwAlign(&B_00452120, PROC_SIZE, 0x800, 0x10);
        }
        if (++B_002DD2F0 == 1) {
            CreateSlotheapSwAlign(&B_00452148, SIDEBAG_SIZE, 0xC8, 0x10);
        }
        if (++B_002DD2F4 == 1) {
            CreateSlotheapSwAlign(&B_00452170, METHOD_SIZE, 0x100, 0x10);
        }
    }
}
}

extern "C" {
s32 StaticInitSlotheaps_1577a0_1578D8(s32, s32);

void func_001578D8(void) {
    StaticInitSlotheaps_1577a0_1578D8(1, STATIC_INIT_PRIORITY);
}
}
