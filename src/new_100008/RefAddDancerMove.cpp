#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct Raw20 { ARGTYPES<2> x; ARGTYPES<2> y; int z; };
extern "C" void AddDancerMove(BASIC *, int, int, int, int, int);
extern "C" const Raw20 RO_002A4058;

CRef RefAddDancerMove(BASIC *object, int count, CRef *args)
{
    Raw20 types;
    int a;
    int b;
    int c;
    int d;
    int e;
    types = RO_002A4058;
    RefSetArgsFromSplice(5, args, &types, &a, &b, &c, &d, &e);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddDancerMove(object, a, b, c, d, e);
    return ref;
}
