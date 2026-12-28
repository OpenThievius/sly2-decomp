#include "slotheaps.h"
#include "sly2.h"
#include "so.h"
#include "ro.h"
#ifndef __mips__
#include "sw.h"
extern SW g_sw;
#endif
#ifdef __mips__
extern char B_003E12D4[];
#else
#define B_003E12D4 ((char *)&g_sw.field_0x3E44)
#endif
struct BASIC;
extern "C" int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);

extern "C" void ReleaseSoRoHierarchy(SO *pso)
{
    RO *pro = pso->field_0x134;
    if (pro) {
        if (--pro->count == 0)
            FreeSlotheapPv((SLOTHEAP *)B_003E12D4, pro);
        pso->field_0x134 = 0;
    }
    for (LO *plo = (LO *)pso->dlChild.head; plo != pso->ploChildEnd; plo = plo->ploNext) {
        if (FIsBasicDerivedFrom(plo, CID_SO))
            ReleaseSoRoHierarchy((SO *)plo);
    }
}
