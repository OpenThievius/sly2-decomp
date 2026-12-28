#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct JSG;
extern "C" void AddSeqRecordAddTaskRequest(JSG *jsg, int oidTask, int state);
extern "C" const ARGTYPES<2> RO_002A3C08;

extern "C" CRef RefCallAddTaskRequest(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3C08;
    int arg0;
    int arg1;
    RefSetArgsFromSplice(2, args, &aotyp, &arg0, &arg1);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordAddTaskRequest((JSG *)object, arg0, arg1);
    return ref;
}
