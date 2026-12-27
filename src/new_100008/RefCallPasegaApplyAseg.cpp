#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" BASIC *PasegaApplyAseg(BASIC *, int, float, float, int);
extern const struct B16 { char b[16]; } RO_002A3AC0;

CRef RefCallPasegaApplyAseg(BASIC *object, int count, CRef *args)
{
    int oid;
    float a;
    float b;
    int c;
    B16 aotyp = RO_002A3AC0;
    CRef ref = RefSetArgsFromSplice(4, args, &aotyp, &oid, &a, &b, &c);
    ref.SetBasic(PasegaApplyAseg(object, oid, a, b, c));
    return ref;
}
