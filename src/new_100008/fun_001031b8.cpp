#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void func_00208078(BASIC *, int, int, int);
extern const ARGTYPES<3> RO_002A3B60;

extern "C" CRef func_001031B8(BASIC *object, int count, CRef *args)
{
    int grfAref;
    int oid;
    int grf;
    ARGTYPES<3> aotyp = RO_002A3B60;
    RefSetArgsFromSplice(3, args, &aotyp, &grfAref, &oid, &grf);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_00208078(object, grfAref, oid, grf);
    return ref;
}
