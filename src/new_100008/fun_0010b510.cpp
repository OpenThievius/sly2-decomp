#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct JT;
struct LO;
extern "C" void AttachJtToTarget(JT *pjt, LO *plo);

extern "C" CRef func_0010B510(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x2012};
    LO *arg;
    RefSetArgsFromSplice(1, args, aotyp, &arg);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AttachJtToTarget((JT *)object, arg);
    return ref;
}
