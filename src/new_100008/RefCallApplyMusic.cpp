#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void AddSeqRecordApplyMusic(BASIC *, int);

extern "C" CRef RefCallApplyMusic(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {19};
    int arg0;
    RefSetArgsFromSplice(1, args, aotyp, &arg0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordApplyMusic(object, arg0);
    return ref;
}
