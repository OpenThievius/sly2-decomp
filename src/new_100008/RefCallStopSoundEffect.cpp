#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct AOT { int v[7]; };
extern "C" void AddSeqRecordStopSoundEffect(BASIC *, int);

extern "C" CRef RefCallStopSoundEffect(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0xE};
    int a;
    RefSetArgsFromSplice(1, args, (const AOT *)aotyp, &a);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    AddSeqRecordStopSoundEffect(object, a);
    return refResult;
}
