#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void LaunchSoAtTarget(BASIC *, int);

extern "C" CRef RefLaunchSoAtTarget(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x2030};
    int pso;
    RefSetArgsFromSplice(1, args, aotyp, &pso);
    CRef ref;
    ref.SetTag(TAGK_Void);
    LaunchSoAtTarget(object, pso);
    return ref;
}
