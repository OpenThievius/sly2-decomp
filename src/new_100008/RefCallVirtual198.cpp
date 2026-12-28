#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct VT { u8 unknown_0x0[0x198]; short delta; short index; void (*fn)(void *, int); };
struct OBJ { u8 unknown_0x0[0xC]; VT *vptr; };

extern "C" CRef RefCallVirtual198(OBJ *object, int count, CRef *args)
{
    int aotyp[1] = {0x2002};
    int arg0;
    RefSetArgsFromSplice(1, args, aotyp, &arg0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    VT *vtable = object->vptr;
    vtable->fn((char *)object + vtable->delta, arg0);
    return ref;
}
