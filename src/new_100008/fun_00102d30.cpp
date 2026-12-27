#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void func_00207CF8(BASIC *, CRef *, int, int, int, int);
extern const ARGTYPES<5> RO_002A3B30;

CRef func_00102D30(BASIC *object, int count, CRef *args)
{
    ARGTYPES<5> aotyp = RO_002A3B30;
    CRef value;
    value.m_tagk = TAGK_Nil;
    int oid1, oid2, oid3, oid4;
    RefSetArgsFromSplice(5, args, &aotyp, &value, &oid1, &oid2, &oid3, &oid4);
    CRef result;
    result.SetTag(TAGK_Void);
    func_00207CF8(object, &value, oid1, oid2, oid3, oid4);
    return result;
}
