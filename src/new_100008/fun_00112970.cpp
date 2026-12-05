struct Obj { int first; int second; int pad0x8; void *vtable; };
extern "C" void *__builtin_new(unsigned int);
extern char D_002CF058[];
#ifndef __mips__
#include <new> /* host: placement new */
#include "fade.h"
#include "lohost.h"

/* On a host the compiler lays the class out (the vptr first, 8-byte pointers) and emits its vtable, so retail's object (vtable stored at 0xC, 0x70 bytes)
   is built as the real class: a FADE whose slots call the functions retail's table D_002CF058 holds (include/lohost.h). */
struct FADEHOST : FADE {
    LOHOST_SLOTS_FADE
};
#endif
Obj *func_00112970()
{
#ifdef __mips__
    Obj *object = (Obj *)__builtin_new(0x70);
    object->vtable = D_002CF058;
    object->first = 0;
    object->second = 0;
    return object;
#else
    void *storage = __builtin_new(sizeof(FADEHOST));
    __builtin_memset(storage, 0, sizeof(FADEHOST));
    return (Obj *)new (storage) FADEHOST;
#endif
}
