#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct VOLBTN;
extern "C" void SetVolbtnRsmg(VOLBTN *pvolbtn, int fOnTrigger, int oidRoot, int oidSM, int oidGoal);
extern const struct B16 { char b[16]; } RO_002A3BF8;

extern "C" CRef RefCallSetVolbtnRsmg(BASIC *object, int count, CRef *args)
{
    int a;
    int b;
    int c;
    int d;
    B16 aotyp = RO_002A3BF8;
    RefSetArgsFromSplice(4, args, (const int *)&aotyp, &a, &b, &c, &d);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetVolbtnRsmg((VOLBTN *)object, a, b, c, d);
    return ref;
}
