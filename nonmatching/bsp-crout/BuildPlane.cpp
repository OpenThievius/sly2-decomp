#include "vu0inline.h"
#include "sly2.h"
#include "ps2inline.h"
struct PLANE { float x, y, z; int w; };
union NORMAL { QW q; float f[4]; };
void BuildPlane(PLANE *pplane, QW pos0, QW pos1, QW pos2)
{
    NORMAL normal;
    QW edge0 = VectorSub(pos1, pos0);
    QW edge1 = VectorSub(pos2, pos0);
    QW cross = CrossProduct(edge0, edge1);
    normal.q = ScaleByReciprocalX(cross, SqrtX(SquaredLength(cross)));
    pplane->w = VectorWordX(DotProduct(normal.q, pos0));
    pplane->y = normal.f[1];
    pplane->z = normal.f[2];
    pplane->x = normal.f[0];
}
