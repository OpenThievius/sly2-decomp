#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void func_0014B468(BASIC *, int);

extern "C" CRef RefSendGuardNoticeMessage(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x207B};
    int plo;
    RefSetArgsFromSplice(1, args, aotyp, &plo);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_0014B468(object, plo);
    return ref;
}
