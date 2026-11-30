#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct Raw8 { char b[8]; };
extern "C" void SetMethod__4CRefP7CMethod(BASIC *, int, int);
extern "C" const Raw8 RO_002A3C70;

CRef RefAddJsgEvent21(BASIC *object, int count, CRef *args)
{
    Raw8 types;
    int a;
    int b;
    types = RO_002A3C70;
    RefSetArgsFromSplice(2, args, &types, &a, &b);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetMethod__4CRefP7CMethod(object, a, b);
    return ref;
}
