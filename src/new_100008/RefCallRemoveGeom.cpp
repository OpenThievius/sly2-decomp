#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3C70;
struct JSG;
extern "C" void AddSeqRecordRemoveGeom(JSG *jsg, int oidObject, int oidGlob);

extern "C" CRef RefCallRemoveGeom(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3C70;
    int arg0;
    int arg1;
    RefSetArgsFromSplice(2, args, &aotyp, &arg0, &arg1);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordRemoveGeom((JSG *)object, arg0, arg1);
    return ref;
}
