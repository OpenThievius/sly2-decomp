// SPDX-License-Identifier: GPL-3.0-or-later
// Retail 0x116CA0-0x117030: one source file, ending at constructor 5 of the list at 0x2C85C0 (config/us/whole_files.tsv).
// The functions in retail order; the bodies are the matched sources of src/MANIFEST.tsv, the rest come from assembly.
#include "splicesizes.h"
#include "include_asm.h"

extern "C" int memcmp(const void *, const void *, unsigned int);

int func_00116ca0(const void *a, const void *b)
{
    return memcmp(a, b, 4);
}

int func_00116CC0(const void *a, const void *b)
{
    return memcmp(a, b, 8);
}

int func_00116CE0(const void *a, const void *b)
{
    return memcmp(a, b, 12);
}

int CompareAb16(const void *pvA, const void *pvB)
{
    return memcmp(pvA, pvB, 16);
}

INCLUDE_ASM(0x116D20); // func_00116D20: two words, not a function compiled from C

// The allocator interface the arrays hold: a vtable pointer and no fields. Slot 2 resizes a block (CAry_Reserve), slot 3 takes
// one word (func_00116D28).
struct ALLOC {
    virtual void Slot1();
    virtual void *Resize(void *pv, int cb, int cbAlign);
    virtual void Slot3(int);
};
struct Holder116D28 {
    int first;
    int second;
    int third;
    int unk0xC;
    int unk0x10;
    ALLOC *object;
};
void func_00116D28(Holder116D28 *self)
{
    self->object->Slot3(self->first);
    self->first = 0;
    self->third = 0;
    self->second = 0;
}

struct CAry { void *data; int count; int max; int elemSize; ALLOC *alloc0; ALLOC *alloc; };

void CAry_Reserve(CAry *ary, int needed)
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

void func_00116E30(CAry *ary, int items, int itemCount)
{
    int elementSize;

    CAry_Reserve(ary, ary->count + itemCount);
    elementSize = ary->elemSize;
    memcpy((char *)ary->data + (elementSize * ary->count), items, elementSize * itemCount);
    ary->count += itemCount;
}

INCLUDE_ASM(0x116EA8); // func_00116EA8: epilogue fragments, nonmatching/ at score 11

int CreateSlotheapSwAlign(int *, int, int, int);
extern int B_002DD2E0;
extern int B_002DD2E4;
extern int B_002DD2E8;
extern int B_002DD2EC;
extern int B_002DD2F0;
extern int B_002DD2F4;
extern int B_004520A8;
extern int B_004520D0;
extern int B_004520F8;
extern int B_00452120;
extern int B_00452148;
extern int B_00452170;

// __static_initialization_and_destruction_0 of the file
void func_00116ED8(int initialize, int priority)
{
    if ((priority == 0xFFFF) && (initialize != 0)) {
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

// _GLOBAL_$I$ of the file: constructor 5
void func_00117010(void)
{
    func_00116ED8(1, 0xFFFF);
}
