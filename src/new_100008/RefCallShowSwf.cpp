#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct JSG;
extern "C" void AddSeqRecordShowSwf(JSG *jsg, s32 oidSwf, s32 arg1, s32 fAsync);
extern "C" const ARGTYPES<3> RO_002A3C88;

extern "C" CRef RefCallShowSwf(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3C88;
    int arg0;
    int arg1;
    int fAsync;
    RefSetArgsFromSplice(3, args, &aotyp, &arg0, &arg1, &fAsync);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordShowSwf((JSG *)object, arg0, arg1, fAsync);
    return ref;
}
