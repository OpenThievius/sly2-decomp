#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void AddSeqRecordSoundEffect(BASIC *, int, int, int, int, float, float, float);
extern const ARGTYPES<7> RO_002A3DC0;

extern "C" CRef RefCallSoundEffect(BASIC *object, int count, CRef *args)
{
    ARGTYPES<7> aotyp = RO_002A3DC0;
    int arg1;
    int arg2;
    int arg3;
    int arg4;
    float arg5;
    float arg6;
    float arg7;
    RefSetArgsFromSplice(7, args, &aotyp, &arg1, &arg2, &arg3, &arg4, &arg5, &arg6, &arg7);
    CRef result;
    result.SetTag(TAGK_Void);
    AddSeqRecordSoundEffect(object, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    return result;
}
