#include "types.h"
#include "blot.h"
/* JOBBLOT under the name the symbol of JobBlot_AddOptionalJob carries */
struct Blot : JOBBLOT {};

extern "C" void JobBlot_AddOptionalJob(Blot *blot, int job)
{
    unsigned ctask = blot->ctaskOptional;
    if (ctask < 16) {
        blot->ataskOptional[ctask].oid = job;
        blot->ctaskOptional = ctask + 1;
    }
}
