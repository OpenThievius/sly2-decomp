#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void AddSeqRecordAddGeom(BASIC *, int, int);
extern "C" const ARGTYPES<2> RO_002A3C70;

CRef RefCallAddGeom(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> types;
    int a;
    int b;
    types = RO_002A3C70;
    RefSetArgsFromSplice(2, args, &types, &a, &b);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordAddGeom(object, a, b);
    return ref;
}
