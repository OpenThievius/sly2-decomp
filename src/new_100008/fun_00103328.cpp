#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct B8 { char b[8]; };
struct B12 { B8 a; int b; };
extern "C" void func_00207FF8(BASIC *, int, int, int);
extern const B12 RO_002A3B60;

CRef Thunk_103328(BASIC *object, int count, CRef *args)
{
    B12 aotyp;
    int a;
    int b;
    int c;
    aotyp = RO_002A3B60;
    RefSetArgsFromSplice(3, args, (const int *)&aotyp, &a, &b, &c);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_00207FF8(object, a, b, c);
    return ref;
}
