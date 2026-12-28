#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" const ARGTYPES<6> RO_002A3D18;
struct JSG;
extern "C" void AddJsgFollowCrv(JSG *jsg, int oidCrv, int fForward, int arg2, int oidSubject, int oidPose, float arg3);

extern "C" CRef RefAddJsgEvent27(BASIC *object, int count, CRef *args)
{
    ARGTYPES<6> aotyp = RO_002A3D18;
    int arg0;
    int arg1;
    int arg2;
    float arg3;
    int arg4;
    int arg5;
    RefSetArgsFromSplice(6, args, &aotyp, &arg0, &arg1, &arg2, &arg3, &arg4, &arg5);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddJsgFollowCrv((JSG *)object, arg0, arg1, arg2, arg4, arg5, arg3);
    return ref;
}
