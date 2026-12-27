#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct OBJ;
extern "C" const ARGTYPES<4> RO_002A3E10;
extern "C" void AddSeqRecordShowBinoc(OBJ *, int, int, int, int);

CRef RefCallShowBinoc(OBJ *object, int count, CRef *args)
{
    ARGTYPES<4> aotyp = RO_002A3E10;
    int arg1;
    int arg2;
    int arg3;
    int arg4;
    RefSetArgsFromSplice(4, args, &aotyp, &arg1, &arg2, &arg3, &arg4);
    CRef result;
    result.SetTag(TAGK_Void);
    AddSeqRecordShowBinoc(object, arg1, arg2, arg3, arg4);
    return result;
}
