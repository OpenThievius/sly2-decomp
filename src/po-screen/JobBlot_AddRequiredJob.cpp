#include "blot.h"
void JobBlot_AddRequiredJob(JOBBLOT *blot, int job)
{
    unsigned count = blot->ctaskA;
    if (count < 16) {
        blot->ataskA[count].oid = job;
        blot->ctaskA = count + 1;
    }
}
