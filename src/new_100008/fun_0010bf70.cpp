#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" BASIC *func_001C4AF8(BASIC *, QW pos);

extern "C" CRef func_0010BF70(BASIC *object, int count, CRef *args)
{
    VECTOR pos;
    int aotyp[1] = {0x2};
    CRef ref = RefSetArgsFromSplice(1, args, aotyp, &pos);
    ref.SetBasic(func_001C4AF8(object, *(QW *)&pos));
    return ref;
}
