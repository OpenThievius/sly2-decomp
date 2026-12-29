#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" const ARGTYPES<6> RO_002A3D30;
struct JSG;
extern "C" void AddJsgGotoPos(JSG *jsg, int oidTarget, float arg1, int arg2, float arg3, int oidSubject, int oidPose);

extern "C" CRef RefAddJsgEvent28(BASIC *object, int count, CRef *args)
{
    ARGTYPES<6> aotyp = RO_002A3D30;
    int arg0;
    float arg1;
    int arg2;
    float arg3;
    int arg4;
    int arg5;
    RefSetArgsFromSplice(6, args, &aotyp, &arg0, &arg1, &arg2, &arg3, &arg4, &arg5);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddJsgGotoPos((JSG *)object, arg0, arg1, arg2, arg3, arg4, arg5);
    return ref;
}
