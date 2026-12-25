// SPDX-License-Identifier: GPL-3.0-or-later
// Retail 0X1AE150-0X1AE7D0: one source file, its end from the constructor list (config/us/whole_files.tsv).
// The heap: one stretch of memory from the end of the program to the end of RAM, taken from its front (memory that stays until
// FreeSw) and from its back (a stack of marks); then the two memory copies.
#include "splicesizes.h"
#include "m2c_macros.h"
#include "types.h"
#include "alloc.h"

#define STATIC_INIT_PRIORITY 0xFFFF

extern "C" {
extern char *g_2f6384; /* the front: the end of what is allocated from it */

extern char *g_2f6388; /* the back: the start of what is allocated from it */

/* The bytes free between the front and the back. */
s32 func_001AE150(int) {
    return (s32)(g_2f6388 - g_2f6384);
}
}

extern "C" void InitCritSect__FP8CRITSECT(void *);

extern "C" char *B_002F638C;

extern "C" int B_002F6390; /* the lock held while the stack is in use */

extern "C" char D_0047220F; /* the end of the program, rounded up by 15 */

extern "C" char *g_2f6380; /* where the front starts */

extern "C" char *g_2f6384_1AE168;

extern "C" char *g_2f6388_1AE168;

extern "C" int g_2f639c; /* the stack's depth, -1 for none */

/* Makes the heap empty. */
extern "C" void func_001AE168(void) {
    char *base = (char *)((sptr)&D_0047220F & ~0xF);
    g_2f6380 = g_2f6384_1AE168 = base;
    g_2f6388_1AE168 = B_002F638C = EE_MEMORY_END;
    g_2f639c = -1;
    InitCritSect__FP8CRITSECT(&B_002F6390);
}

extern "C" {
/* Empty: a check left out of the game. */
void CheckForOutOfMemory__Fv(void) {
}
}

extern "C" void CheckForOutOfMemory__Fv_1AE1D0(s32);

/* Takes memory from the front. */
extern "C" void *PvAllocSwImpl__Fi(ALLOCREQ *request) {
    if (request->cb != 0) {
        CheckForOutOfMemory__Fv_1AE1D0(request->cb);
        s32 alignment = request->cbAlign;
        char *lastUsed = g_2f6384 - 1;
        char *aligned = (char *)(((uptr)lastUsed + alignment) & -alignment);
        g_2f6384 = aligned + ((request->cb + 0xF) & -0x10);
        return aligned;
    }
    return 0;
}

extern "C" void CopyAb__FPvT0Ui_1AE238(void *, void *, unsigned);

extern "C" void *PvAllocSwImpl__Fi_1AE238(ALLOCREQ *);

extern "C" void *PvAllocSwCopyImpl__FiPv(ALLOCREQ *request, void *source) {
    ALLOCREQ saved = *request;
    void *result = PvAllocSwImpl__Fi_1AE238(&saved);
    if (result != 0) {
        CopyAb__FPvT0Ui_1AE238(result, source, request->cb);
    }
    return result;
}

extern "C" void *PvAllocSwImpl__Fi_1AE2A0(ALLOCREQ *);

extern "C" void *memset(void *, int, unsigned);

extern "C" void *PvAllocSwClearImpl__Fi(ALLOCREQ *request) {
    ALLOCREQ saved = *request;
    void *result = PvAllocSwImpl__Fi_1AE2A0(&saved);
    if (result != 0) {
        memset(result, 0, request->cb);
    }
    return result;
}

extern "C" {
extern char *g_2f6380_1AE300;

/* Gives back everything taken from the front. */
void FreeSw__Fv(void) {
    g_2f6384 = g_2f6380_1AE300;
}
}

extern "C" {
void CheckForOutOfMemory__Fv_1AE318(s32);

/* Takes memory from the back: it lasts until FreeStackImpl goes back to the mark below it. */
void *PvAllocStackImpl__Fi(ALLOCREQ *request) {
    s32 size;
    char *result;

    size = request->cb;
    result = 0;
    if (size != 0) {
        CheckForOutOfMemory__Fv_1AE318(size);
        result = (char *)((uptr)(g_2f6388 - ((request->cb + 0xF) & ~0xF)) & -request->cbAlign);
        g_2f6388 = result;
    }
    return result;
}
}

extern "C" void *PvAllocStackImpl__Fi_1AE378(ALLOCREQ *);

extern "C" void *PvAllocStackClearImpl__Fi(ALLOCREQ *request) {
    ALLOCREQ saved;
    void *result;
    saved = *request;
    result = PvAllocStackImpl__Fi_1AE378(&saved);
    if (result != 0) {
        memset(result, 0, request->cb);
    }
    return result;
}

extern "C" void EnterCritSect__FP8CRITSECT(s32 *);

extern "C" s32 B_002F6390_1AE3D8;

extern "C" char *B_002F63A0[]; /* the marks: the back at each depth */

extern "C" s32 g_2f639c_1AE3D8;

/* Marks the back, and keeps other threads off it. */
extern "C" void InitStackImpl__Fv(void) {
    s32 depth;

    EnterCritSect__FP8CRITSECT(&B_002F6390_1AE3D8);
    depth = g_2f639c_1AE3D8 + 1;
    g_2f639c_1AE3D8 = depth;
    B_002F63A0[depth] = g_2f6388;
}

extern "C" void LeaveCritSect__FP8CRITSECT(void *);

extern "C" char *B_002F63A0_1AE428[];

extern "C" char *g_2f6388_1AE428;

/* Gives back what was taken from the back since the last mark. */
extern "C" void FreeStackImpl__Fv(void) {
    g_2f6388_1AE428 = B_002F63A0_1AE428[g_2f639c--];
    LeaveCritSect__FP8CRITSECT(&B_002F6390);
}

extern "C" {
void InitStackImpl__Fv_1AE478();

/* CStackFrame (stackframe.h): a mark for the length of a scope. */
s32 CStackFrame_Construct(s32 frame) {
    InitStackImpl__Fv_1AE478();
    return frame;
}
}

extern "C" {
void FreeStackImpl__Fv_1AE4A0();

void __builtin_delete_1AE4A0(s32);

void CStackFrame_Destructor(s32 frame, s32 destroyFlags) {
    FreeStackImpl__Fv_1AE4A0();
    if (destroyFlags & 1 /* deleted, not only destroyed */) {
        __builtin_delete_1AE4A0(frame);
    }
}
}

extern "C" {
/* The C library's allocator is not used: this one gives nothing. */
s32 malloc(unsigned int) {
    return 0;
}
}

extern "C" {
void free(void) {
}
}

struct SwAllocRequest { int size; int alignment; };

void *PvAllocSwClearImpl__Fi_1AE4F8(SwAllocRequest *request);

void *__builtin_new(unsigned size)
{
    SwAllocRequest request;
    request.size = size;
    request.alignment = 16;
    return PvAllocSwClearImpl__Fi_1AE4F8(&request);
}

extern "C" {
/* Memory from operator new stays until FreeSw. */
void __builtin_delete(void) {
}
}

/* Copies quadwords: what is left over by four first, then four at a time. */
extern "C" void CopyAqw__FPvT0i(s128 *destination, s128 *source, s32 count) {
    s32 remainder = count & 3;
    s32 counter;
    s32 blockCount = count - remainder;
    if (remainder != 0) {
        counter = remainder;
        do {
            s128 quadword = *source++;
            counter--;
            *destination++ = quadword;
        } while (counter != 0);
    }
    for (counter = 0; counter < blockCount; counter += 4) {
        s128 first = source[0];
        s128 second = source[1];
        s128 third = source[2];
        s128 fourth = source[3];
        source += 4;
        destination[0] = first;
        destination[1] = second;
        destination[2] = third;
        destination[3] = fourth;
        destination += 4;
    }
}

extern "C" void CopyAqw__FPvT0i_1AE5A0(void *, void *, int);

/* Copies memory by the largest unit that both addresses and the size are a multiple of: a quadword, a word or a byte. */
void CopyAb__FPvT0Ui(void *destination, void *source, unsigned int byteCount)
{
    uptr misalignment = (uptr)destination | (uptr)source | byteCount;
    if ((misalignment & 3) != 0) {
        unsigned char *destinationByte = (unsigned char *)destination;
        unsigned char *sourceByte = (unsigned char *)source;
        unsigned int index = 0;
        if (byteCount != 0) {
            do {
                *destinationByte++ = *sourceByte++;
                index++;
            } while (index < byteCount);
        }
    } else if ((misalignment & 0xf) != 0) {
        int wordCount = byteCount >> 2;
        unsigned int *destinationWord = (unsigned int *)destination;
        byteCount = wordCount & 3;
        unsigned int *sourceWord = (unsigned int *)source;
        int counter;
        int blockWords = wordCount - byteCount;
        if (byteCount != 0) {
            counter = byteCount;
            do {
                *destinationWord++ = *sourceWord++;
                counter--;
            } while (counter != 0);
        }
        if (blockWords > 0) {
            counter = 0;
            do {
                unsigned int first = sourceWord[0];
                counter += 4;
                unsigned int second = sourceWord[1];
                unsigned int third = sourceWord[2];
                unsigned int fourth = sourceWord[3];
                destinationWord[0] = first;
                sourceWord += 4;
                destinationWord[1] = second;
                destinationWord[2] = third;
                destinationWord[3] = fourth;
                destinationWord += 4;
            } while (counter < blockWords);
        }
    } else {
        CopyAqw__FPvT0i_1AE5A0(destination, source, byteCount >> 4);
    }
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

/* The static initializer: counts this file in as a user of each script node heap; the first user creates the heap. */
void StaticInitSlotheaps_1ae678(s32 initialize, s32 priority) {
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
s32 StaticInitSlotheaps_1ae678_1AE7B0(s32, s32);

void GlobalCtorSlotheaps_1ae7b0(void) {
    StaticInitSlotheaps_1ae678_1AE7B0(1, STATIC_INIT_PRIORITY);
}
}
