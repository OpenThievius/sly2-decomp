#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void AttachPt_FAddTaskStateRequest(BASIC *, int, int);
extern const ARGTYPES<2> RO_002A3C08;

extern "C" CRef RefCallAttachPtAddTaskStateRequest(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3C08;
    int arg0;
    int arg1;
    RefSetArgsFromSplice(2, args, &aotyp, &arg0, &arg1);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AttachPt_FAddTaskStateRequest(object, arg0, arg1);
    return ref;
}
