// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "mount.h"
enum OID { OID_NONE = -1 };
/* Adds a part record to the mount, when it has room for one. */
void UseStepguardDeathAnimation(MOUNT *pmount, int oidPart, OID oidObject)
{
    if ((unsigned)pmount->crec < 4) {
        MOUNTREC *prec = &pmount->arec[pmount->crec++];
        prec->oidPart = oidPart;
        prec->oidObject = oidObject;
    }
}
