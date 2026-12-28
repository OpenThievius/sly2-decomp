#include "blot.h"
extern "C" void JobBlot_AddRequiredJob(JOBBLOT *blot, int job)
{
    unsigned ctask = blot->ctaskRequired;
    if (ctask < 16) {
        blot->ataskRequired[ctask].oid = job;
        blot->ctaskRequired = ctask + 1;
    }
}
