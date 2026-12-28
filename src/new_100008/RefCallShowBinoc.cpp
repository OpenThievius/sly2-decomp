#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct OBJ;
extern "C" const ARGTYPES<4> RO_002A3E10;
extern "C" void AddSeqRecordShowBinoc(OBJ *, int, int, int, int fAsync);

extern "C" CRef RefCallShowBinoc(OBJ *object, int count, CRef *args)
{
    ARGTYPES<4> aotyp = RO_002A3E10;
    int arg0;
    int arg1;
    int arg2;
    int fAsync;
    RefSetArgsFromSplice(4, args, &aotyp, &arg0, &arg1, &arg2, &fAsync);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordShowBinoc(object, arg0, arg1, arg2, fAsync);
    return ref;
}
