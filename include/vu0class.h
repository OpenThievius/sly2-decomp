/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Vector helpers that build VU_VECTOR temporaries (include/vu.h): C++ only, kept apart from vu0inline.h because several sources declare their own
   VU_VECTOR or VU_FLOAT (a union or a struct), which a shared class would redefine. A source that includes this header uses vu.h's classes. */
#ifndef SLY2_VU0CLASS_H
#define SLY2_VU0CLASS_H
#include "matrix3q.h"
#include "vu.h"
#include "vu0inline.h"
#ifdef __mips__ /* the PS2 build; a host (no __mips__) gets the plain C form after the #else */
/* first.xyz . second.xyz - first.w in lane x: the signed distance of a point (second) to a plane (first: normal in xyz, offset in w).
   One helper for the ACC chain, as SquaredLength. Retail builds both scratch quadwords as VU_VECTOR temporaries (two calls to their
   constructor at 0x2564B8, stores after the chain): the outputs are the objects themselves, not a member, which is what keeps the frame at
   two slots. `products` is not early-clobber: retail shares it with the plane where local-alloc ties them (FObstacleContainsPos), and not
   where both inputs live on the stack (FtndCptnSquishConstraint). Read lane x with LaneX or with FloatFromWord(VectorWordX(...)) */
static inline QW PlaneDistance(QW plane, QW point)
{
    VU_VECTOR products, one;
    asm("vmul.xyz %0, %2, %3\n\tvaddw.x %1, $vf0, $vf0w\n\tvadday.x $ACC, %0, %0y\n\tvmaddaz.x $ACC, %1, %0z\n\tvmsubw.x %0, %1, %2w" : "=j"(products), "=&j"(one) : "j"(plane), "j"(point));
    return products.m_q;
}
/* each row of `first` through the three rows of `second`, lanes xyz: first times second. Each asm writes an element of the returned struct, not a
   local, so GCC gives each output an intermediate with a stack home (three dead sqc2 at 0x90, 0xA0 and 0xB0 in SoHitTurner_Update); one helper because
   the three homes are live together. The rows of `second` are read into locals first: retail loads them once, before the row
   stores (func_0022FD38). Ruled 2026-12-22 */
static inline MATRIX3Q TransformRows3(const MATRIX3Q &first, const MATRIX3Q &second) return product
{
    QW row0 = second.row[0], row1 = second.row[1], row2 = second.row[2];
    asm("vmulax.xyz $ACC, %1, %4x\n\tvmadday.xyz $ACC, %2, %4y\n\tvmaddz.xyz %0, %3, %4z"
        : "=j"(product.row[0]) : "j"(row0), "j"(row1), "j"(row2), "j"(first.row[0]));
    asm("vmulax.xyz $ACC, %1, %4x\n\tvmadday.xyz $ACC, %2, %4y\n\tvmaddz.xyz %0, %3, %4z"
        : "=j"(product.row[1]) : "j"(row0), "j"(row1), "j"(row2), "j"(first.row[1]));
    asm("vmulax.xyz $ACC, %1, %4x\n\tvmadday.xyz $ACC, %2, %4y\n\tvmaddz.xyz %0, %3, %4z"
        : "=j"(product.row[2]) : "j"(row0), "j"(row1), "j"(row2), "j"(first.row[2]));
}
#else /* !__mips__ */
/* Host form (include/vu0inline.h has the host's conventions): plane.xyz . point.xyz - plane.w in lane x, summed (x + y) + z then minus w as ACC
   does; lanes y and z hold the products y*y' and z*z', w is plane's. No VU_VECTOR temporaries: their out-of-line constructor only shaped
   retail's frame */
static inline QW PlaneDistance(QW plane, QW point)
{
    HostVector4 normal = HostVectorFromQuad(plane), position = HostVectorFromQuad(point);
    float productX = normal.lane[0] * position.lane[0], productY = normal.lane[1] * position.lane[1], productZ = normal.lane[2] * position.lane[2];
    float accumulator = productX + productY;
    accumulator = accumulator + productZ;
    normal.lane[0] = accumulator - normal.lane[3];
    normal.lane[1] = productY;
    normal.lane[2] = productZ;
    return HostQuadFromVector(normal);
}
/* TransformRows3 above; lane w, which vmaddz.xyz leaves alone, is 0 here */
static inline MATRIX3Q TransformRows3(const MATRIX3Q &first, const MATRIX3Q &second)
{
    MATRIX3Q product;
    HostVector4 rows[3];
    int i, k;
    for (k = 0; k < 3; k++)
        rows[k] = HostVectorFromQuad(second.row[k]);
    for (i = 0; i < 3; i++) {
        HostVector4 weights = HostVectorFromQuad(first.row[i]);
        HostVector4 sum;
        for (k = 0; k < 3; k++)
            sum.lane[k] = rows[0].lane[k] * weights.lane[0] + rows[1].lane[k] * weights.lane[1] + rows[2].lane[k] * weights.lane[2];
        sum.lane[3] = 0.0f;
        product.row[i] = HostQuadFromVector(sum);
    }
    return product;
}
#endif /* __mips__ */

#endif
