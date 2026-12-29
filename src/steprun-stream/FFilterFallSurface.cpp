#include "types.h"
#include "geom.h"
#include "oxa.h"
struct OXA;
extern "C" {
int FFilterHitTestDefault(OXA *poxaIgnore, GEOM *pgeom);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
int FFilterFallSurface(OXA *arg0, GEOM *pgeom) {
    if ((pgeom->grf & (1L << 48)) != 0 && FIsBasicDerivedFrom((BASIC *)pgeom->pso, 0x59) != 0)
        return 1;
    return FFilterHitTestDefault(arg0, pgeom);
}
}
