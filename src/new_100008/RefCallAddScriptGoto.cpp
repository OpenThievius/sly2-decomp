#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" CRef *SetScriptValueObject(CRef *, BASIC *);
extern "C" void AddScriptGoto(BASIC *, int, float, int);
extern const ARGTYPES<3> RO_002A3C60;
extern "C" CRef RefCallAddScriptGoto(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp;
    int a;
    float b;
    int c;
    aotyp = RO_002A3C60;
    RefSetArgsFromSplice(3, args, &aotyp, &a, &b, &c);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddScriptGoto(object, a, b, c);
    return ref;
}
