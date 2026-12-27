#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct JSG;
extern "C" void AddSeqRecordSoundEffect(JSG *, int, int, int, int, float, float, float);
extern const ARGTYPES<7> RO_002A3DC0;

extern "C" CRef RefCallSoundEffect(JSG *jsg, int count, CRef *args)
{
    ARGTYPES<7> aotyp = RO_002A3DC0;
    int arg0;
    int arg1;
    int arg2;
    int arg3;
    float arg4;
    float arg5;
    float arg6;
    RefSetArgsFromSplice(7, args, &aotyp, &arg0, &arg1, &arg2, &arg3, &arg4, &arg5, &arg6);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordSoundEffect(jsg, arg0, arg1, arg2, arg3, arg4, arg5, arg6);
    return ref;
}
