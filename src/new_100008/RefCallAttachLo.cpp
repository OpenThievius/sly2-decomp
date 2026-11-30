#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct B8 { char b[8]; };
extern "C" void func_001A58D0(BASIC *, int, int);
extern const B8 RO_002A3A68;

CRef RefCallAttachLo(BASIC *object, int count, CRef *args)
{
    B8 aotyp;
    int oid;
    int arg;
    aotyp = RO_002A3A68;
    RefSetArgsFromSplice(2, args, (const int *)&aotyp, &oid, &arg);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001A58D0(object, oid, arg);
    return ref;
}
