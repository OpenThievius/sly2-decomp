#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct LAUNCH;
struct SO;
extern "C" void LaunchSoAtTarget(LAUNCH *plaunch, SO *pso);

extern "C" CRef RefLaunchSoAtTarget(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x2030};
    SO *pso;
    RefSetArgsFromSplice(1, args, aotyp, &pso);
    CRef ref;
    ref.SetTag(TAGK_Void);
    LaunchSoAtTarget((LAUNCH *)object, pso);
    return ref;
}
