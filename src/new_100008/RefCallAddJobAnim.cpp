#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct OBJ;
extern "C" const ARGTYPES<5> RO_002A3FE8;
struct JOB;
extern "C" void AddJobAnim(JOB *pjob, s32 nState, s32 oid, s32 oidSel, s32 oidAnim, s32 nLevelRow);

extern "C" CRef RefCallAddJobAnim(OBJ *object, int count, CRef *args)
{
    ARGTYPES<5> aotyp = RO_002A3FE8;
    int state;
    int oid;
    int oidSel;
    int oidAnim;
    int levelRow;
    RefSetArgsFromSplice(5, args, &aotyp, &state, &oid, &oidSel, &oidAnim, &levelRow);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddJobAnim((JOB *)object, state, oid, oidSel, oidAnim, levelRow);
    return ref;
}
