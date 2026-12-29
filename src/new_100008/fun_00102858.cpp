#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3B18;
struct STEP;
extern "C" void SetStepHullPartByOid(STEP *pstep, s32 key, s32 arg2);

extern "C" CRef func_00102858(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3B18;
    int key;
    int arg0;
    RefSetArgsFromSplice(2, args, &aotyp, &key, &arg0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetStepHullPartByOid((STEP *)object, key, arg0);
    return ref;
}
