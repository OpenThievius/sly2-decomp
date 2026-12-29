// SPDX-License-Identifier: GPL-3.0-or-later
#include "geom.h"
#include "oxa.h"

extern "C" {
int FFilterOxa(OXA *poxaIgnore, GEOM *pgeom);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);

int func_0021FB18(OXA *poxaIgnore, GEOM *pgeom) {
    if (FIsBasicDerivedFrom((BASIC *)pgeom->pso, 0x59) != 0) {
        return 1;
    }
    return FFilterOxa(poxaIgnore, pgeom);
}
}
