#include "asega.h"
/* The label event (kind 11) with an id, or 0. */
extern "C" ASEGEVENT *PeaFindAsegLabel(ASEG *paseg, int id)
{
    for (int i = 0; i < paseg->cea; i++) {
        ASEGEVENT *p = &paseg->aea[i];
        if ((p->eatyp == 11) & (p->id == id))
            return p;
    }
    return 0;
}
