#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct STEPGUARD;
struct LO;
extern "C" void func_0014B468(STEPGUARD *pguard, LO *plo);

extern "C" CRef RefSendGuardNoticeMessage(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x207B};
    LO *plo;
    RefSetArgsFromSplice(1, args, aotyp, &plo);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_0014B468((STEPGUARD *)object, plo);
    return ref;
}
