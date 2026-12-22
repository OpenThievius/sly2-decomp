#include "types.h"
#include "vu0inline.h"
// VU_FLOAT * VU_VECTOR: the vector scaled by the float in lane x (vmulx.xyzw)
struct VU_FLOAT { QW m_q; };
struct VU_VECTOR { QW m_q; };
VU_VECTOR operator*(VU_FLOAT vuf, VU_VECTOR vuv);
VU_VECTOR operator*(VU_FLOAT vuf, VU_VECTOR vuv)
{
    VU_VECTOR product;
    product.m_q = VectorScaleX(vuv.m_q, vuf.m_q);
    return product;
}
