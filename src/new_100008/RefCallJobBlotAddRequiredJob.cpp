#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void JobBlot_AddRequiredJob(BASIC *, int job);

CRef RefCallJobBlotAddRequiredJob(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int job;
    RefSetArgsFromSplice(1, args, aotyp, &job);
    CRef ref;
    ref.SetTag(TAGK_Void);
    JobBlot_AddRequiredJob(object, job);
    return ref;
}
