#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void SeekAsega(BASIC *, int, float, float);
extern const struct B12 { int w[3]; } RO_002A3AF8;

CRef RefCallSeekAsega(BASIC *object, int count, CRef *args)
{
    int a;
    float b;
    float c;
    B12 aotyp = RO_002A3AF8;
    RefSetArgsFromSplice(3, args, (const int *)&aotyp, &a, &b, &c);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SeekAsega(object, a, b, c);
    return ref;
}
