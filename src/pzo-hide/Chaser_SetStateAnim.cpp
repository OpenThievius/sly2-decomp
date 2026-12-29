#include "pzo_hide.h"

extern "C" void Chaser_SetStateAnim(char *self, unsigned state, int oid, int flags)
{
    if (state < 5) {
        CHASER *chaser = (CHASER *)self;
        chaser->aentry[state].oid = oid;
        chaser->aentry[state].flags = flags;
    }
}
