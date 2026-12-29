#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct JSG;
extern "C" void AddSeqRecordVoice(JSG *jsg, int oidStream, int arg1, int fAsync);
extern "C" const ARGTYPES<3> RO_002A3E48;

extern "C" CRef RefCallVoice(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3E48;
    int arg0;
    int arg1;
    int fAsync;
    RefSetArgsFromSplice(3, args, &aotyp, &arg0, &arg1, &fAsync);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordVoice((JSG *)object, arg0, arg1, fAsync);
    return ref;
}
