#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct AIMSTATE;
extern "C" void SetGuardAimJumpAnim(AIMSTATE *paim, s32 id, float, float, float, float);
extern const ARGTYPES<5> RO_002A3BA0;

extern "C" CRef func_00104558(BASIC *object, int count, CRef *args)
{
    int id;
    float g0;
    float g1;
    float g2;
    float g3;
    ARGTYPES<5> aotyp = RO_002A3BA0;
    RefSetArgsFromSplice(5, args, &aotyp, &id, &g0, &g1, &g2, &g3);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetGuardAimJumpAnim((AIMSTATE *)object, id, g0, g1, g2, g3);
    return ref;
}
