#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" const ARGTYPES<6> RO_002A3D00;
struct JSG;
extern "C" void AddJsgMoveToFlagged(JSG *jsg, int oidTarget, int fAsync, int oidSubject, int oidPose, float uStick, float dsDone);

extern "C" CRef RefAddJsgEvent24_Flag(BASIC *object, int count, CRef *args)
{
    ARGTYPES<6> aotyp = RO_002A3D00;
    int arg0;
    float arg1;
    float arg2;
    int fAsync;
    int arg3;
    int arg4;
    RefSetArgsFromSplice(6, args, &aotyp, &arg0, &arg1, &arg2, &fAsync, &arg3, &arg4);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddJsgMoveToFlagged((JSG *)object, arg0, fAsync, arg3, arg4, arg1, arg2);
    return ref;
}
