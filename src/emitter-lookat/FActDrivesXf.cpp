// SPDX-License-Identifier: GPL-3.0-or-later
#include "act.h"
extern "C" int FActDrivesXf(ACT *pact)
{
    ACT *pactFirst = pact->pxf->pactFirst;
    if (pactFirst == pact) return 1;
    if (pactFirst != 0 && pactFirst->kind == 5 && ((ACTADJ *)pactFirst)->pactBase == pact) return 1;
    return 0;
}
