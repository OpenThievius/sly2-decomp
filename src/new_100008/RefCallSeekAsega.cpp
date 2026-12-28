#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct ASEGA;
extern "C" void SeekAsega(ASEGA *pasega, int seek, float dtLocal, float svtLocal);
extern const ARGTYPES<3> RO_002A3AF8;

extern "C" CRef RefCallSeekAsega(BASIC *object, int count, CRef *args)
{
    int seek;
    float dtLocal;
    float svtLocal;
    ARGTYPES<3> aotyp = RO_002A3AF8;
    RefSetArgsFromSplice(3, args, &aotyp, &seek, &dtLocal, &svtLocal);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SeekAsega((ASEGA *)object, seek, dtLocal, svtLocal);
    return ref;
}
