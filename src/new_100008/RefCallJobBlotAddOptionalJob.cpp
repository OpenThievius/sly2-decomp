#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct Blot;
extern "C" void JobBlot_AddOptionalJob(Blot *blot, int job);

extern "C" CRef RefCallJobBlotAddOptionalJob(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int job;
    RefSetArgsFromSplice(1, args, aotyp, &job);
    CRef ref;
    ref.SetTag(TAGK_Void);
    JobBlot_AddOptionalJob((Blot *)object, job);
    return ref;
}
