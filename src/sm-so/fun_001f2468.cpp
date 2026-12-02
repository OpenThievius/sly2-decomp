#include "sly2.h"
#include "so.h"
#ifndef __mips__
#include "sw.h"
extern SW B_003DD490;
#endif
struct RO { u8 unknown_0x0[8]; s32 count; };
#ifdef __mips__
extern char B_003E12D4[];
#else
#define B_003E12D4 ((char *)&B_003DD490.field_0x3E44)
#endif
extern "C" void FreeSlotheapPv(char *, RO *);
extern "C" int FIsBasicDerivedFrom(LO *, int);
extern "C" void func_001F2468(SO *);

extern "C" void func_001F2468(SO *pso)
{
    RO *ref = pso->field_0x134;
    if (ref) {
        if (--ref->count == 0)
            FreeSlotheapPv(B_003E12D4, ref);
        pso->field_0x134 = 0;
    }
    for (LO *plo = (LO *)pso->dlChild.head; plo != pso->ploChildEnd; plo = plo->ploNext) {
        if (FIsBasicDerivedFrom(plo, 0x30))
            func_001F2468((SO *)plo);
    }
}
