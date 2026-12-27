#include "sly2.h"
#include "vu0inline.h"
#include "ps2inline.h"
#include "geom.h"

extern "C" void BuildPlane(GEOMSURF *, QW, QW, QW);

extern "C" void IntegrateCloth(GEOM *pgeom, float dt)
{
    QW *avel = (QW *)pgeom->plvo->avel;
    QW *aaccel = (QW *)pgeom->plvo->field_0x4;
    QW *apos = pgeom->shapeLocal.apos;
    float sSqMax = 0.0f;
    for (int ipos = 0; ipos < pgeom->shapeLocal.cpos; ipos++) {
        QW velOld = avel[ipos];
        QW posOld = apos[ipos];
        VectorHolder dtScale = VectorHolderFromFloat(dt);
        QW vel = ScaleAddX(velOld, aaccel[ipos], dtScale.m_q);
        VectorHolder halfScale = VectorHolderFromFloat(dt * 0.5f);
        QW pos = ScaleAddTwoX(posOld, velOld, halfScale.m_q, vel, halfScale.m_q);
        if (pgeom->generationBound != -1) {
            if (LaneXMoved(SquaredLength(VectorSub(posOld, pos))) > 1.0f)
                pgeom->generationBound = -1;
        }
        float sSq = LaneXMoved(SquaredLength(pos));
        apos[ipos] = pos;
        avel[ipos] = vel;
        if (sSqMax < sSq)
            sSqMax = sSq;
    }
    pgeom->radius = Sqrt(sSqMax);
    GEOMSURF *asurf = pgeom->shapeLocal.asurf;
    GEOMTRI *atri = pgeom->plvo->atri;
    for (int itri = 0; itri < pgeom->shapeLocal.csurf; itri++) {
        GEOMSURF *psurf = &asurf[itri];
        GEOMTRI *ptri = &atri[itri];
        BuildPlane(psurf, apos[ptri->aipos[0]], apos[ptri->aipos[1]], apos[ptri->aipos[2]]);
    }
}
