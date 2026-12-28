#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct LO;
struct SW;
extern "C" LO *func_001C4AF8(SW *psw, QW pos);

extern "C" CRef func_0010BF70(BASIC *object, int count, CRef *args)
{
    VECTOR pos;
    int aotyp[1] = {0x2};
    CRef ref = RefSetArgsFromSplice(1, args, aotyp, &pos);
    ref.SetBasic((BASIC *)func_001C4AF8((SW *)object, *(QW *)&pos));
    return ref;
}
