// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "oxa.h"
#include "geom.h"
#include "so.h"
#include "stgswitch.h"
/* the filter's first argument, read only here: a local view */
struct Arg0_175820 { u8 unknown_0x0[0x74]; int field_0x74; };
extern "C" {
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
int FSenseOccluder(Arg0_175820 *pfilter, GEOM *pgeom) {
    if ((pgeom->grf & (1L << 48)) != 0)
        return 0;
    SO *pso = pgeom->pso;
    if ((pso->poxa->grf & 4) != 0)
        return 0;
    if (pfilter->field_0x74 != 0 && FIsBasicDerivedFrom(pso, CID_STGSWITCH) != 0)
        return 0;
    return FIsBasicDerivedFrom(pgeom->pso, 0x33) == 0;
}
}
