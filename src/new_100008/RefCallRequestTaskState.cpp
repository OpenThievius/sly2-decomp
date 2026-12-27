#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void RequestTaskState(BASIC *, int, int);
extern const ARGTYPES<2> RO_002A4000;

CRef RefCallRequestTaskState(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A4000;
    int state;
    int job;
    RefSetArgsFromSplice(2, args, &aotyp, &state, &job);
    CRef result;
    result.SetTag(TAGK_Void);
    RequestTaskState(object, state, job);
    return result;
}
