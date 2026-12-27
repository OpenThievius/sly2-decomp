#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void AddScriptRun(BASIC *, int, int, int);
extern const ARGTYPES<3> RO_002A3C50;

CRef Thunk_106098(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3C50;
    int oid;
    int field_0x8;
    int field_0xC;
    RefSetArgsFromSplice(3, args, &aotyp, &oid, &field_0x8, &field_0xC);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddScriptRun(object, oid, field_0x8, field_0xC);
    return ref;
}
