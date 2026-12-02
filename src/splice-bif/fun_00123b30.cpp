#include "cref.h"
#ifndef __mips__
#include "sw.h"
extern SW B_003DD490;
#endif
extern "C" CRef *CRef_ConstructBasic(CRef *, int);
#ifdef __mips__
extern "C" int B_003E0FA4;
#else
#define B_003E0FA4 (*(int *)&B_003DD490.ptaskRestart)
#endif
extern "C" CRef *func_00123B30(CRef *pref)
{
    CRef_ConstructBasic(pref, B_003E0FA4);
    return pref;
}
