#include "cref.h"
#ifndef __mips__
#include "sw.h"
extern SW B_003DD490;
#endif
extern "C" CRef *CRef_ConstructBasic(CRef *, int);
#ifdef __mips__
extern "C" int B_003E0FA0;
#else
#define B_003E0FA0 (*(int *)&B_003DD490.ptaskCurrent)
#endif
extern "C" CRef *func_00123B00(CRef *pref)
{
    CRef_ConstructBasic(pref, B_003E0FA0);
    return pref;
}
