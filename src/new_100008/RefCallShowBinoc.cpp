#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct OBJ;
extern "C" const ARGTYPES<4> RO_002A3E10;
struct JSG;
extern "C" void AddSeqRecordShowBinoc(JSG *jsg, s32 oidPlayer, s32 oidFocus, s32 oidAnchor, s32 fAsync);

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
    AddSeqRecordShowBinoc((JSG *)object, arg0, arg1, arg2, fAsync);
    return ref;
}
