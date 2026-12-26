#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void RequestTaskState(BASIC *, int, int);
extern const ARGTYPES<2> RO_002A4000;

CRef RefCallRequestTaskState(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp;
    int first;
    int second;
    aotyp = RO_002A4000;
    RefSetArgsFromSplice(2, args, &aotyp, &first, &second);
    CRef ref;
    ref.SetTag(TAGK_Void);
    RequestTaskState(object, first, second);
    return ref;
}
