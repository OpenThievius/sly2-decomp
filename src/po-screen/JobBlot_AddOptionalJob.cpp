#include "types.h"
#include "blot.h"
/* JOBBLOT under its own name, so JobBlot_AddOptionalJob keeps its symbol */
struct Blot : JOBBLOT {};

void JobBlot_AddOptionalJob(Blot *blot, int job)
{
    unsigned count = blot->ctaskB;
    if (count < 16) {
        blot->ataskB[count].oid = job;
        blot->ctaskB = count + 1;
    }
}
