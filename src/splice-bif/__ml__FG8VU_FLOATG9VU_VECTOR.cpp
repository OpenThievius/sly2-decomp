#include "types.h"
#include "vu0inline.h"
// VU_FLOAT * VU_VECTOR: the vector scaled by the float in lane x (vmulx.xyzw)
struct VU_FLOAT { QW m_q; };
struct VU_VECTOR { QW m_q; };
VU_VECTOR operator*(VU_FLOAT scale, VU_VECTOR vector);
VU_VECTOR operator*(VU_FLOAT scale, VU_VECTOR vector)
{
    VU_VECTOR product;
    product.m_q = VectorScaleX(vector.m_q, scale.m_q);
    return product;
}
