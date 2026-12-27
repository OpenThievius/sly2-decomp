#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void AddSeqRecordRetractMusic(BASIC *, int);

extern "C" CRef RefCallRetractMusic(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x13};
    int arg;
    RefSetArgsFromSplice(1, args, aotyp, &arg);
    CRef result;
    result.SetTag(TAGK_Void);
    AddSeqRecordRetractMusic(object, arg);
    return result;
}
