#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct VT198 { u8 unknown_0x0[0x198]; short delta; short index; void (*fn)(void *, int); };
struct OBJ198 { u8 unknown_0x0[0xC]; VT198 *vptr; };

extern "C" CRef RefCallVirtual198(OBJ198 *object, int count, CRef *args)
{
    int aotyp[1] = {0x2002};
    int arg0;
    RefSetArgsFromSplice(1, args, aotyp, &arg0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    VT198 *vtable = object->vptr;
    vtable->fn((char *)object + vtable->delta, arg0);
    return ref;
}
