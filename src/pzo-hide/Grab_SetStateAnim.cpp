#include "pzo_hide.h"

extern "C" void Grab_SetStateAnim(char *self, unsigned state, int oid, int flags)
{
    if (state < 3) {
        GRAB *grab = (GRAB *)self;
        grab->aentry[state].oid = oid;
        grab->aentry[state].flags = flags;
    }
}
