#include "dl.h"
#include "types.h"
#include "asega.h"

extern "C" {
void SetAsegaMasterSpeed(ASEGA *, f32);

void SetAsegsvtMaster(ASEG *aseg, f32 svtMaster) {
    CListWalk walk(&aseg->dlAsega);
    ASEGA *asega;

    asega = (ASEGA *)aseg->dlAsega.head;
    if (asega != 0) {
        do {
            SetAsegaMasterSpeed(asega, svtMaster);
            asega = asega->pasegaNext;
        } while (asega != 0);
    }
    aseg->svtMaster = svtMaster;
}

}
