#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct STGSWITCH;
extern "C" void AddStgActionTaskStates(STGSWITCH *pstg, int first, int second);
extern const ARGTYPES<2> RO_002A3C08;

extern "C" CRef RefCallAddStgActionPostJob(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3C08;
    int arg0;
    int arg1;
    RefSetArgsFromSplice(2, args, &aotyp, &arg0, &arg1);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddStgActionTaskStates((STGSWITCH *)object, arg0, arg1);
    return ref;
}
