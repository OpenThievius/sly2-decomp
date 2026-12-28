#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" const ARGTYPES<5> RO_002A3C98;
extern "C" void AddSeqRecordSetSmGoal(BASIC *, int, int, int, int fAsync, int);

extern "C" CRef RefCallSetSmGoal(BASIC *object, int count, CRef *args)
{
    ARGTYPES<5> aotyp = RO_002A3C98;
    int arg0;
    int arg1;
    int arg2;
    int fAsync;
    int arg3;
    RefSetArgsFromSplice(5, args, &aotyp, &arg0, &arg1, &arg2, &fAsync, &arg3);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordSetSmGoal(object, arg0, arg1, arg2, fAsync, arg3);
    return ref;
}
