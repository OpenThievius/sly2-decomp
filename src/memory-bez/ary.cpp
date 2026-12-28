// SPDX-License-Identifier: GPL-3.0-or-later
// Retail 0x116CA0-0x117030: one source file, ending at constructor 5 of the list at 0x2C85C0 (config/us/whole_files.tsv).
// The functions in retail order; the bodies are the matched sources of src/MANIFEST.tsv, the rest come from assembly.
#include "slotheaps.h"
#include "splicesizes.h"
#include "include_asm.h"

extern "C" int memcmp(const void *, const void *, unsigned int);

int func_00116ca0(const void *a, const void *b)
{
    return memcmp(a, b, 4);
}

extern "C" int CompareBytes8(const void *a, const void *b)
{
    return memcmp(a, b, 8);
}

extern "C" int CompareBytes12(const void *a, const void *b)
{
    return memcmp(a, b, 12);
}

int CompareAb16(const void *pvA, const void *pvB)
{
    return memcmp(pvA, pvB, 16);
}

INCLUDE_ASM(0x116D20); // func_00116D20: two words, not a function compiled from C

// The allocator interface the arrays hold: a vtable pointer and no fields.
struct ALLOC {
    virtual void Slot1();
    virtual void *Resize(void *pv, int cb, int cbAlign);
    virtual void Free(void *pv);
};

struct CAry { void *data; int count; int max; int elemSize; ALLOC *alloc0; ALLOC *alloc; };

/* CAry under the name the symbol of CAry_Free carries */
struct Holder116D28 : CAry {};

// releases the array's block and empties it
extern "C" void CAry_Free(Holder116D28 *ary)
{
    ary->alloc->Free(ary->data);
    ary->data = 0;
    ary->max = 0;
    ary->count = 0;
}

extern "C" void CAry_Reserve(CAry *ary, int needed)
{
    int max = ary->max;
    if (max < needed) {
        int newMax;
        if (needed < 0x200) {
            newMax = 8;
            if (max) newMax = max;
            if (newMax < needed) {
                do newMax <<= 1; while (newMax < needed);
            }
        } else {
            newMax = (needed + 0x3FF) & ~0x3FF;
        }
        void *result = ary->alloc->Resize(ary->data, newMax * ary->elemSize, 4);
        ary->data = result;
        ary->max = newMax;
    }
}

extern "C" int memcpy(void *, int, int);

// appends itemCount elements
extern "C" void CAry_Append(CAry *ary, int items, int itemCount)
{
    CAry_Reserve(ary, ary->count + itemCount);
    int elementSize = ary->elemSize;
    memcpy((char *)ary->data + (elementSize * ary->count), items, elementSize * itemCount);
    ary->count += itemCount;
}

INCLUDE_ASM(0x116EA8); // func_00116EA8: epilogue fragments

extern int g_cinitSlotheapPair;
extern int g_cinitSlotheapVarb;
extern int g_cinitSlotheapFrame;
extern int g_cinitSlotheapProc;
extern int g_cinitSlotheapSidebag;
extern int g_cinitSlotheapMethod;

// __static_initialization_and_destruction_0 of the file
void func_00116ED8(int fInit, int priority)
{
    if ((priority == 0xFFFF) && (fInit != 0)) {
        if (++g_cinitSlotheapPair == 1) {
            CreateSlotheapSwAlign(&g_slotheapPair, PAIR_SIZE, 0x2000, 0x10);
        }
        if (++g_cinitSlotheapVarb == 1) {
            CreateSlotheapSwAlign(&g_slotheapVarb, VARB_SIZE, 0x800, 0x10);
        }
        if (++g_cinitSlotheapFrame == 1) {
            CreateSlotheapSwAlign(&g_slotheapFrame, FRAME_SIZE, 0x200, 0x10);
        }
        if (++g_cinitSlotheapProc == 1) {
            CreateSlotheapSwAlign(&g_slotheapProc, PROC_SIZE, 0x800, 0x10);
        }
        if (++g_cinitSlotheapSidebag == 1) {
            CreateSlotheapSwAlign(&g_slotheapSidebag, SIDEBAG_SIZE, 0xC8, 0x10);
        }
        if (++g_cinitSlotheapMethod == 1) {
            CreateSlotheapSwAlign(&g_slotheapMethod, METHOD_SIZE, 0x100, 0x10);
        }
    }
}

// the file's static constructor
extern "C" void StaticInitSlotheaps_116ed8_thunk(void)
{
    func_00116ED8(1, 0xFFFF);
}
