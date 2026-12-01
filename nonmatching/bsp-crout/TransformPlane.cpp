#include "vu0inline.h"
#include "sly2.h"
#include "ps2inline.h"
/* 0x2564C0 only returns its argument (default constructor of a quadword holder); 0x2564A8 stores the quadword and returns the address */
extern "C" QW *func_002564C0(QW *);
extern "C" QW *func_002564A8(QW *, QW);
extern "C" void SetPlane(QW *, QW, float);
extern "C" QW TransformPlane(MATRIX4 *pmat, QW plane)
{
    QW result;
    QW copy;
    QW *rows = (QW *)pmat;
    func_002564C0(&copy);
    copy = plane;
    QW normal = TransformVector(plane, rows[0], rows[1], rows[2]);
    QW translation = rows[3];
    func_002564A8(&result, plane);
    float offset = ((float *)&result)[3];
    QW moved = ScaleAddX(translation, normal, VectorFromFloat(offset));
    float distance = LaneX(DotProduct(moved, normal));
    SetPlane(&result, GeneralFromVector(normal), distance);
    return result;
}
