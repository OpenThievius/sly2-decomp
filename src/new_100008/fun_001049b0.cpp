#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct SM;
extern "C" void func_001F0128(SM *psm, int oidRoot, int oidInitial, int grfapl);
extern const ARGTYPES<3> RO_002A3BE0;

CRef Thunk_1049B0(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3BE0;
    int oidRoot;
    int oidInitial;
    int grfapl;
    RefSetArgsFromSplice(3, args, &aotyp, &oidRoot, &oidInitial, &grfapl);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001F0128((SM *)object, oidRoot, oidInitial, grfapl);
    return ref;
}
