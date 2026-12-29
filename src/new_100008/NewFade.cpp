#include "factory.h"
extern char g_vtableFade[];
#ifndef __mips__
#include <new> /* host: placement new */
#include "fade.h"
#include "lohost.h"

/* On a host the compiler lays the class out (the vptr first, 8-byte pointers) and emits its vtable, so the object the game builds (vtable pointer at 0xC, 0x70 bytes)
   is built as the real class: a FADE whose methods call the functions that the table g_vtableFade holds (include/lohost.h). */
struct FADEHOST : FADE {
    LOHOST_SLOTS_FADE
};
#endif
extern "C" NEWBASIC *NewFade()
{
#ifdef __mips__
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x70);
    pobject->pvtbl = g_vtableFade;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
#else
    void *storage = __builtin_new(sizeof(FADEHOST));
    __builtin_memset(storage, 0, sizeof(FADEHOST));
    return (NEWBASIC *)new (storage) FADEHOST;
#endif
}
