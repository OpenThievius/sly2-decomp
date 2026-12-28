#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" const ARGTYPES<4> RO_002A3C78;
extern "C" void AddSeqRecordCallAnimation(BASIC *, int, int, int fAsync, int);

extern "C" CRef RefCallCallAnimation(BASIC *object, int count, CRef *args)
{
    ARGTYPES<4> aotyp = RO_002A3C78;
    int arg0;
    int arg1;
    int fAsync;
    int arg2;
    RefSetArgsFromSplice(4, args, &aotyp, &arg0, &arg1, &fAsync, &arg2);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordCallAnimation(object, arg0, arg1, fAsync, arg2);
    return ref;
}
