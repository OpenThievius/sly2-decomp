#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct OBJ;
extern "C" const ARGTYPES<4> RO_002A3E68;
extern "C" void AddSeqRecordDanceMove(OBJ *, int, int, int, float);

extern "C" CRef RefCallDanceMove(OBJ *object, int count, CRef *args)
{
    ARGTYPES<4> aotyp = RO_002A3E68;
    float arg0;
    int arg1;
    int arg2;
    int arg3;
    RefSetArgsFromSplice(4, args, &aotyp, &arg0, &arg1, &arg2, &arg3);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordDanceMove(object, arg1, arg2, arg3, arg0);
    return ref;
}
