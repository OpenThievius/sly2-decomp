#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void func_001BBD48(BASIC *, int, int);
extern const ARGTYPES<2> RO_002A3C08;

CRef RefCallAddStgActionPostJob(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp;
    int first;
    int second;
    aotyp = RO_002A3C08;
    RefSetArgsFromSplice(2, args, &aotyp, &first, &second);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001BBD48(object, first, second);
    return ref;
}
