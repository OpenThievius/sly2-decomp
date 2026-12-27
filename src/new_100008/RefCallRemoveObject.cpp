#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void AddSeqRecordRemoveObject(BASIC *, float, int, int);
extern "C" const ARGTYPES<3> RO_002A3D78;

CRef RefCallRemoveObject(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3D78;
    int arg1;
    float arg2;
    int arg3;
    RefSetArgsFromSplice(3, args, &aotyp, &arg1, &arg2, &arg3);
    CRef result;
    result.SetTag(TAGK_Void);
    AddSeqRecordRemoveObject(object, arg2, arg1, arg3);
    return result;
}
