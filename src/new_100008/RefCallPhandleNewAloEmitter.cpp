#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

extern "C" const ARGTYPES<2> RO_002A3A88;
extern "C" BASIC *func_001F8510(BASIC *, int id, int dof);
extern "C" CRef RefCallPhandleNewAloEmitter(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3A88;
    int id;
    int dof;
    CRef ref = RefSetArgsFromSplice(2, args, &aotyp, &id, &dof);
    ref.SetBasic(func_001F8510(object, id, dof));
    return ref;
}
