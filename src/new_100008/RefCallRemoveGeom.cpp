#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct Raw8 { char b[8]; };
extern "C" const Raw8 RO_002A3C70;
extern "C" void AddSeqRecordRemoveGeom(BASIC *, int, int);
CRef RefCallRemoveGeom(BASIC *object, int count, CRef *args)
{
    Raw8 types;
    int a;
    int b;
    types = RO_002A3C70;
    RefSetArgsFromSplice(2, args, &types, &a, &b);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordRemoveGeom(object, a, b);
    return ref;
}
