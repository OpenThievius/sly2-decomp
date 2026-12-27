#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct JSG;
extern "C" void AddSeqRecordRetractMusic(JSG *, int);

extern "C" CRef RefCallRetractMusic(JSG *jsg, int count, CRef *args)
{
    int aotyp[1] = {0x13};
    int arg0;
    RefSetArgsFromSplice(1, args, aotyp, &arg0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordRetractMusic(jsg, arg0);
    return ref;
}
