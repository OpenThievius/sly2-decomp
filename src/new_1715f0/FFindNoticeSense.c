#include "types.h"
#include "clock.h"
#include "guardview.h"
#include "goals.h"
extern float D_FLT_002BE610;
struct NOTICE *PsenseFindNotice(struct STEPGUARD *pguard, struct PO *ptarget, void *pknowledge);
int FFindNoticeSense(struct GOALNOTICE *notice) {
    struct STEPGUARDVIEW *sense = (struct STEPGUARDVIEW *)notice->pstep;
    struct GOALREACTRANGE *found = PsenseFindNotice(sense, notice->ptarget, sense->palert);
    notice->prange = found;
    if (found != 0) {
        return 1;
    }
    sense = (struct STEPGUARDVIEW *)notice->pstep;
    if (sense->tCooldown < g_2dded0.t) {
        sense->tCooldown = g_2dded0.t + D_FLT_002BE610;
    }
    return 0;
}
