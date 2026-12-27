// SPDX-License-Identifier: GPL-3.0-or-later
#include "asega.h"

enum OID { OID_dummy };
extern "C" ASEGEVENT *PeaFindAsegLabel(ASEG *, int);

float TFindAsegLabel(ASEG *paseg, OID oid)
{
    ASEGEVENT *pevt = PeaFindAsegLabel(paseg, oid);
    if (pevt)
        return pevt->tLocal;
    return 0.0f;
}
