#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct JOB;
extern "C" void AddJobCompleteEvent(JOB *, int event);

extern "C" CRef RefCallAddJobCompleteEvent(JOB *job, int count, CRef *args)
{
    int aotyp[1] = {0x104E};
    int event;
    RefSetArgsFromSplice(1, args, aotyp, &event);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddJobCompleteEvent(job, event);
    return ref;
}
