#include "sly2.h"
#include "lsg.h"
#define FLT_MAX 3.4028235e38f
struct SO;
struct GEOM;
extern "C" int ClsgClipEdgeToObject(GEOM *, QW, QW, int, LSG *);
/* The object of apso that the edge from start to end enters first, its segment in *plsg; bit 0 of grf passes over a segment that
   begins at start. The list holds shapes (GEOM) under the SO type of the symbol's name. */
extern "C" SO *PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(int grf, QW start, QW end, int cpso, SO **apso, LSG *plsg)
{
    float uBest = FLT_MAX;
    SO *psoBest = 0;
    LSG alsg[2];
    for (int ipso = 0; ipso < cpso; ipso++) {
        SO *pso = apso[ipso];
        int clsg = ClsgClipEdgeToObject((GEOM *)pso, start, end, 2, alsg);
        int ilsg = 0;
        if (clsg > 0 && alsg[0].as[0] == 0.0f) {
            if (grf & 1)
                ilsg = 1;
        }
        if (ilsg < clsg && alsg[ilsg].as[0] < uBest) {
            uBest = alsg[ilsg].as[0];
            psoBest = pso;
            if (plsg != 0)
                *plsg = alsg[ilsg];
        }
    }
    return psoBest;
}
