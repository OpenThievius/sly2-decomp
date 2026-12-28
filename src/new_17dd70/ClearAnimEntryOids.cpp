#include "pzo_hide.h"
extern "C" void ClearAnimEntryOids(void *unused, int count, ANIMENTRY *pentry)
{
    if (count > 0) {
        do {
            pentry->oid = -1;
            pentry++;
        } while (--count != 0);
    }
}
