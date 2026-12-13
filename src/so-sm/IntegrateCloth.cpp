#include "sly2.h"
#include "vu0inline.h"
#include "ps2inline.h"

struct TRI { int aipos[3]; };
struct PLANE { QW normal; QW extra; };
struct CLOTHDATA { QW *avel; QW *aaccel; TRI *atri; };
struct CLOTH {
    char pad0[8];
    float rMax;
    char pad0C[4];
    CLOTHDATA *pdata;
    char pad14[0x78 - 0x14];
    int cpos;
    QW *apos;
    int ctri;
    PLANE *aplane;
    char pad88[0xA8 - 0x88];
    int fStretch;
};
extern "C" void BuildPlane(PLANE *, QW, QW, QW);

extern "C" void IntegrateCloth(CLOTH *pcloth, float dt)
{
    QW *avel = pcloth->pdata->avel;
    QW *aaccel = pcloth->pdata->aaccel;
    QW *apos = pcloth->apos;
    float rSqMax = 0.0f;
    for (int index = 0; index < pcloth->cpos; index++) {
        QW velOld = avel[index];
        QW posOld = apos[index];
        VectorHolder dtScale = VectorHolderFromFloat(dt);
        QW vel = ScaleAddX(velOld, aaccel[index], dtScale.m_q);
        VectorHolder halfScale = VectorHolderFromFloat(dt * 0.5f);
        QW pos = ScaleAddTwoX(posOld, velOld, halfScale.m_q, vel, halfScale.m_q);
        if (pcloth->fStretch != -1) {
            if (LaneXMoved(SquaredLength(VectorSub(posOld, pos))) > 1.0f)
                pcloth->fStretch = -1;
        }
        float rSq = LaneXMoved(SquaredLength(pos));
        apos[index] = pos;
        avel[index] = vel;
        if (rSqMax < rSq)
            rSqMax = rSq;
    }
    pcloth->rMax = Sqrt(rSqMax);
    PLANE *aplane = pcloth->aplane;
    TRI *atri = pcloth->pdata->atri;
    for (int itri = 0; itri < pcloth->ctri; itri++) {
        PLANE *pplane = &aplane[itri];
        TRI *ptri = &atri[itri];
        BuildPlane(pplane, apos[ptri->aipos[0]], apos[ptri->aipos[1]], apos[ptri->aipos[2]]);
    }
}
