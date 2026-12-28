#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct JOBBLOT;
extern "C" void JobBlot_AddRequiredJob(JOBBLOT *blot, int job);

extern "C" CRef RefCallJobBlotAddRequiredJob(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int job;
    RefSetArgsFromSplice(1, args, aotyp, &job);
    CRef ref;
    ref.SetTag(TAGK_Void);
    JobBlot_AddRequiredJob((JOBBLOT *)object, job);
    return ref;
}
