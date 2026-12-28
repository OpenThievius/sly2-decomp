#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;

extern "C" void func_001FF108(BASIC *, int, float volume, int pan);
extern const ARGTYPES<3> RO_002A3F30;

extern "C" CRef func_0010C120(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3F30;
    int id;
    float volume;
    int pan;
    RefSetArgsFromSplice(3, args, &aotyp, &id, &volume, &pan);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001FF108(object, id, volume, pan);
    return ref;
}
