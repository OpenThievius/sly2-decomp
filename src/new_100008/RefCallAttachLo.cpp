#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void func_001A58D0(BASIC *, int, int);
extern const ARGTYPES<2> RO_002A3A68;

CRef RefCallAttachLo(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp;
    int oid;
    int arg;
    aotyp = RO_002A3A68;
    RefSetArgsFromSplice(2, args, &aotyp, &oid, &arg);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001A58D0(object, oid, arg);
    return ref;
}
