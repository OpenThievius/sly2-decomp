#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct B8 { int w[3]; };
extern "C" void func_0013C3B8(BASIC *, int, int, int);
extern const B8 RO_002A3F78;

CRef RefCallAddLootDef(BASIC *object, int count, CRef *args)
{
    B8 aotyp;
    int a;
    int b;
    int c;
    aotyp = RO_002A3F78;
    RefSetArgsFromSplice(3, args, (const int *)&aotyp, &a, &b, &c);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_0013C3B8(object, a, b, c);
    return ref;
}
