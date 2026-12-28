#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct JSG;
extern "C" void func_001E1A90(JSG *jsg, s32 oidTarget, s32 oidSubject, s32 fAsync);
extern const ARGTYPES<3> RO_002A3C88;

extern "C" CRef RefCallAddSeqRecord58(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3C88;
    int arg0;
    int arg1;
    int fAsync;
    RefSetArgsFromSplice(3, args, &aotyp, &arg0, &arg1, &fAsync);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001E1A90((JSG *)object, arg0, arg1, fAsync);
    return ref;
}
