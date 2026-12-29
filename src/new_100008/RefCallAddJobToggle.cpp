#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct OBJ;
extern "C" const ARGTYPES<4> RO_002A3FD8;
struct JOB;
extern "C" void AddJobToggle(JOB *job, int oid, int state, int oidParent, int levelRow);

extern "C" CRef RefCallAddJobToggle(OBJ *object, int count, CRef *args)
{
    ARGTYPES<4> aotyp = RO_002A3FD8;
    int oid;
    int state;
    int oidParent;
    int levelRow;
    RefSetArgsFromSplice(4, args, &aotyp, &oid, &state, &oidParent, &levelRow);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddJobToggle((JOB *)object, oid, state, oidParent, levelRow);
    return ref;
}
