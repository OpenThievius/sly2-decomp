#include "types.h"
#include "geom.h"
extern "C" {
int FFilterHitTestDefault(int, GEOM *);
int FIsBasicDerivedFrom(void *, int);
int func_0020CFC0(int arg0, GEOM *pgeom) {
    if ((pgeom->grf & (0x8000L << 0x21)) != 0 && FIsBasicDerivedFrom(pgeom->pso, 0x59) != 0)
        return 1;
    return FFilterHitTestDefault(arg0, pgeom);
}
}
