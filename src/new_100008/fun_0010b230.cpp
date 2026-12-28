#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct JT;
struct BYTES8;
extern "C" void func_00142310(JT *self, BYTES8 *ppair11CC, QW vecLaunch, QW omega, float g11C4, float g11C8, float g11D4, float g11D8);
extern const ARGTYPES<7> RO_002A3ED8;

extern "C" CRef func_0010B230(BASIC *object, int count, CRef *args)
{
    ARGTYPES<7> aotyp = RO_002A3ED8;
    VECTOR pair11CC;
    VECTOR vecLaunch;
    VECTOR omega;
    float g11C4;
    float g11C8;
    float g11D4;
    float g11D8;
    RefSetArgsFromSplice(7, args, &aotyp, &g11C4, &g11C8, &pair11CC, &g11D4, &g11D8, &vecLaunch, &omega);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_00142310((JT *)object, (BYTES8 *)&pair11CC, *(QW *)&vecLaunch, *(QW *)&omega, g11C4, g11C8, g11D4, g11D8);
    return ref;
}
