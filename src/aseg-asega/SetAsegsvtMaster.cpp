// SPDX-License-Identifier: GPL-3.0-or-later
#include "dl.h"
#include "types.h"
#include "asega.h"

extern "C" {
void SetAsegaMasterSpeed(ASEGA *, f32);

void SetAsegsvtMaster(ASEG *aseg, f32 svtMaster) {
    CListWalk walk(&aseg->dlAsega);

    for (ASEGA *asega = (ASEGA *)aseg->dlAsega.head; asega != 0; asega = asega->pasegaNext)
        SetAsegaMasterSpeed(asega, svtMaster);
    aseg->svtMaster = svtMaster;
}

}
