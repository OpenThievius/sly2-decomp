#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void RequestTaskState(BASIC *, int, int);
extern const ARGTYPES<2> RO_002A4000;

extern "C" CRef RefCallRequestTaskState(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A4000;
    int request;
    int causeArg;
    RefSetArgsFromSplice(2, args, &aotyp, &request, &causeArg);
    CRef ref;
    ref.SetTag(TAGK_Void);
    RequestTaskState(object, request, causeArg);
    return ref;
}
