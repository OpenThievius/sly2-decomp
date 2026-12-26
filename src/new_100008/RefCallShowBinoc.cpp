#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct OBJ;
extern "C" const ARGTYPES<4> RO_002A3E10;
extern "C" void AddSeqRecordShowBinoc(OBJ *, int, int, int, int);

CRef RefCallShowBinoc(OBJ *object, int count, CRef *args)
{
    ARGTYPES<4> types;
    int a;
    int b;
    int c;
    int d;
    types = RO_002A3E10;
    RefSetArgsFromSplice(4, args, &types, &a, &b, &c, &d);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordShowBinoc(object, a,b,c,d);
    return ref;
}
