#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct JSG;
extern "C" void AddSeqRecordRemoveObject(JSG *jsg, int oidObject, int fAsync, float dt);
extern "C" const ARGTYPES<3> RO_002A3D78;

extern "C" CRef RefCallRemoveObject(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3D78;
    int arg0;
    float arg1;
    int fAsync;
    RefSetArgsFromSplice(3, args, &aotyp, &arg0, &arg1, &fAsync);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordRemoveObject((JSG *)object, arg0, fAsync, arg1);
    return ref;
}
