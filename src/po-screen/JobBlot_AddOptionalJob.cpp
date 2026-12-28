#include "types.h"
#include "blot.h"
extern "C" void JobBlot_AddOptionalJob(JOBBLOT *blot, int job)
{
    unsigned ctask = blot->ctaskOptional;
    if (ctask < 16) {
        blot->ataskOptional[ctask].oid = job;
        blot->ctaskOptional = ctask + 1;
    }
}
