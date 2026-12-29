// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
extern "C" {
int FIsGuardInSgs(STEPGUARD *, int);
struct LO;
QW ConvertAloPos(LO *from, LO *to, QW position);
int FFindSurfaceAlongUp(float, float, QW *, s64, void *);
struct GEOM;
extern "C" int FFilterFallSurface(OXA *arg0, GEOM *pgeom);
extern QW g_adposGuardGroundProbe[5];
extern float g_2c3e50;
extern float g_2c3e54;
}
extern "C" int FGuardOffGround(FALLCHECK *pfallcheck)
{
    STEPGUARD *pguard = pfallcheck->pguard;
    if (pguard->psoSurface == 0 && pguard->modePath == -1 && pguard->field_0x4A0 != 0 && !FIsGuardInSgs(pguard, 0x13)) {
        unsigned iprobe = 0;
        QW *pposProbe = g_adposGuardGroundProbe;
        do {
            QW pos = ConvertAloPos(pfallcheck->pguard, 0, *pposProbe);
            if (FFindSurfaceAlongUp(g_2c3e50, g_2c3e54, &pos, 1, (void *)FFilterFallSurface))
                break;
            iprobe++;
            pposProbe++;
        } while (iprobe < 5);
        return (iprobe < 5) ^ 1;
    }
    return 0;
}
