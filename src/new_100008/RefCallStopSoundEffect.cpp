#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void AddSeqRecordStopSoundEffect(BASIC *, int);

extern "C" CRef RefCallStopSoundEffect(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0xE};
    int arg;
    RefSetArgsFromSplice(1, args, aotyp, &arg);
    CRef result;
    result.SetTag(TAGK_Void);
    AddSeqRecordStopSoundEffect(object, arg);
    return result;
}
