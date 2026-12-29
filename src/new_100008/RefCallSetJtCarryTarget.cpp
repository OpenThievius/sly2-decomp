#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct JT;
struct LO;
extern "C" void SetJtCarryTarget(JT *pjt, LO *ptarget);

extern "C" CRef RefCallSetJtCarryTarget(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x2030};
    int ptarget;
    RefSetArgsFromSplice(1, args, aotyp, &ptarget);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetJtCarryTarget((JT *)object, (LO *)ptarget);
    return ref;
}
