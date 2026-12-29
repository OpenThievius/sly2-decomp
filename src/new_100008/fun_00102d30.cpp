#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct STEPGUARD;
struct BASIC;
extern "C" void UseGuardDirAnimationsImmediate(STEPGUARD *pguard, CRef *pref, int oid0, int oid1, int oid2, int oid3);
extern const ARGTYPES<5> RO_002A3B30;

extern "C" CRef func_00102D30(BASIC *object, int count, CRef *args)
{
    ARGTYPES<5> aotyp = RO_002A3B30;
    CRef list;
    list.m_tagk = TAGK_Nil;
    int oid0, oid1, oid2, oid3;
    RefSetArgsFromSplice(5, args, &aotyp, &list, &oid0, &oid1, &oid2, &oid3);
    CRef ref;
    ref.SetTag(TAGK_Void);
    UseGuardDirAnimationsImmediate((STEPGUARD *)object, &list, oid0, oid1, oid2, oid3);
    return ref;
}
