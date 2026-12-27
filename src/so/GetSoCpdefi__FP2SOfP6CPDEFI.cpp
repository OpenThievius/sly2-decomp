#include "sly2.h"
#include "xf.h"
#include "so.h"
#include "cm.h"
#include "clock.h"
#include "tn.h"
extern "C" CLOCK g_2dded0;
extern "C" QW VelocityXfAtPos(XF *pxf, XF *pxfBase, QW pos);
void TiltMatUpright(MATRIX3 *, MATRIX3 *, MATRIX3 *);
extern "C" float atan2f(float, float);

void GetSoCpdefi(SO *pso, float dt, CPDEFI *pcpdefi)
{
    XF *pxf = pso->pxfRoot;
    MATRIX3 *pmat = (MATRIX3 *)&pxf->matWorld;
    QW pos = pxf->matWorld.row[3];
    pcpdefi->pos = pos;
    pcpdefi->vel = VelocityXfAtPos(pxf, 0, pos);
    MATRIX3 up;
    TiltMatUpright(pmat, 0, &up);
    pcpdefi->radHome = atan2f(-up.mat[0][1], -up.mat[0][0]);
    pcpdefi->sAdjust = 100.0f;
    pcpdefi->grfcpd = 0;
    pcpdefi->tMoveLast = g_2dded0.t;
    pcpdefi->cfk = TNFOLLOW_ACROSS;
}
