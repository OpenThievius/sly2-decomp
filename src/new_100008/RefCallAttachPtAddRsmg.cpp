#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void AttachPt_FAddRsmg(BASIC *, int, int, int);
extern const ARGTYPES<3> RO_002A3B88;

extern "C" CRef RefCallAttachPtAddRsmg(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3B88;
    int arg0;
    int arg1;
    int arg2;
    RefSetArgsFromSplice(3, args, &aotyp, &arg0, &arg1, &arg2);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AttachPt_FAddRsmg(object, arg0, arg1, arg2);
    return ref;
}
