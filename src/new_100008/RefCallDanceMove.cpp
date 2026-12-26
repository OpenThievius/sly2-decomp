#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct OBJ;
extern "C" const ARGTYPES<4> RO_002A3E68;
extern "C" void AddSeqRecordDanceMove(OBJ *, int, float, int, int);

CRef RefCallDanceMove(OBJ *object, int count, CRef *args)
{
    ARGTYPES<4> types;
    float a;
    int b;
    int c;
    int d;
    types = RO_002A3E68;
    RefSetArgsFromSplice(4, args, &types, &a, &b, &c, &d);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordDanceMove(object, b,a,c,d);
    return ref;
}
