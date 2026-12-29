#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct ATTACHPT;
extern "C" void AttachPt_FAddTaskStateRequest(ATTACHPT *pattach, int oid, int state);
extern const ARGTYPES<2> RO_002A3C08;

extern "C" CRef RefCallAttachPtAddTaskStateRequest(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3C08;
    int arg0;
    int arg1;
    RefSetArgsFromSplice(2, args, &aotyp, &arg0, &arg1);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AttachPt_FAddTaskStateRequest((ATTACHPT *)object, arg0, arg1);
    return ref;
}
