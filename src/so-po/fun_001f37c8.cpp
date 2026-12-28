#include "sly2.h"
#include "pathzone.h"
#include "link.h"
#include "phys.h"
#include "so.h"
extern "C" int FFindDlEntry(void *, void *);
extern "C" void RemoveDlEntry(DL *pdl, void *pv);
extern "C" void AppendDlEntry(DL *pdl, void *pv);
extern "C" void ResetPathzoneQuery(void *, void *);
void func_001F37C8(SO *so, PATHZONE *region)
{
    LINK *link = so->pphys->plink;
    PATHZONE *old = link->zone;
    if (old == region) return;
    if (old) {
        if (FFindDlEntry(&old->dlItem, link))
            RemoveDlEntry(&old->dlItem, link);
    }
    if (region) {
        if (FFindDlEntry(&region->dlItem, link)) {
            link->zone = region;
            return;
        }
        AppendDlEntry(&region->dlItem, link);
        ResetPathzoneQuery(region, link->region);
    }
    link->zone = region;
}
