// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
extern "C" void AddGuardAimOid(STEPGUARD *pguard, int oid)
{
    if (oid != -1) {
        unsigned count = pguard->caoid;
        if (count < 8) {
            pguard->aoid[count] = oid;
            pguard->caoid = count + 1;
        }
    }
}
