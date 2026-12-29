#include "mount.h"
extern "C" void Mount_SetStateAnim(MOUNT *pmount, unsigned state, int oid, int flags)
{
    if (state < sizeof(pmount->aentry) / sizeof(pmount->aentry[0]))
    {
        pmount->aentry[state].oid = oid;
        pmount->aentry[state].flags = flags;
    }
}
