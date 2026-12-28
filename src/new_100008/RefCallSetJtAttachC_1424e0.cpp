#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3EB8;
extern "C" void func_001424E0(BASIC *, int, int, int);

extern "C" CRef RefCallSetJtAttachC_1424e0(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3EB8;
    int request;
    int target;
    RefSetArgsFromSplice(2, args, &aotyp, &request, &target);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001424E0(object, request, target, -1);
    return ref;
}
