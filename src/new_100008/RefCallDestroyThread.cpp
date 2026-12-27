#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct JSG;
extern "C" void AddSeqRecordDestroyThread(JSG *, int);

extern "C" CRef RefCallDestroyThread(JSG *jsg, int count, CRef *args)
{
    int aotyp[1] = {6};
    int arg0;
    RefSetArgsFromSplice(1, args, aotyp, &arg0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordDestroyThread(jsg, arg0);
    return ref;
}
