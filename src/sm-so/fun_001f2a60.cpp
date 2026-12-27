#include "sly2.h"
#include "so.h"
#include "geom.h"
extern "C" void func_001F2A60(SO *pso, GEOM *pgeom) {
    if (pgeom->grf & (1UL << 50)) {
        pgeom->grf &= ~(1UL << 50);
        if ((int)(pso->grfo >> 0x3C) & 1) {
            AddSoGeomToOxa(pso, pgeom);
        }
    }
}
