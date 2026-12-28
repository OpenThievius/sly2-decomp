#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct JT;
struct LO;
extern "C" void PutDownJtCarry(JT *pjt, LO *ptarget);

extern "C" CRef RefCallPutDownJtCarry(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x2002};
    int ptarget;
    RefSetArgsFromSplice(1, args, aotyp, &ptarget);
    CRef ref;
    ref.SetTag(TAGK_Void);
    PutDownJtCarry((JT *)object, (LO *)ptarget);
    return ref;
}
