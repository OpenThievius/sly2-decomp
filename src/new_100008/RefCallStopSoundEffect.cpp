#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct JSG;
extern "C" void AddSeqRecordStopSoundEffect(JSG *, int);

extern "C" CRef RefCallStopSoundEffect(JSG *jsg, int count, CRef *args)
{
    int aotyp[1] = {0xE};
    int arg0;
    RefSetArgsFromSplice(1, args, aotyp, &arg0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordStopSoundEffect(jsg, arg0);
    return ref;
}
