/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The register interfaces of retail's VU0 microprograms (ruled 2026-12-23, docs/contributing/exceptions.md), one group of helpers per entry point.
   A microprogram reads and writes fixed $vf registers, so its helpers hold them as local register variables: the loads and stores are the compiler's
   own moves, and each asm is one instruction, the vcallms that starts the microprogram (its inputs as operands) or the wait for it (cfc2.i of $vi0 or
   vnop, the results as outputs). A function body names no register and holds no asm. Only vcallms entry points belong here.
   Each group's comment lists every register the microprogram overwrites, read from its microcode in the executable. The vcallms does not tell the
   compiler about them: a value GCC keeps in one of those registers between the start and the wait would be lost, so a new caller has to be
   checked for it (a match is, by its bytes). C++ only, PS2 only: no host forms yet. */
#ifndef SLY2_MICROPROGRAMS_H
#define SLY2_MICROPROGRAMS_H
#ifndef __cplusplus
#error "microprograms.h takes references: C++ only"
#endif
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#ifdef __mips__

/* 0x60: product = first * second. In: vf1 to vf4 the rows of first, vf5 to vf8 those of second. Out: vf5 to vf8 the rows of the product.
   Overwrites vf5, vf6, vf7, vf8, ACC and the flags. __ml__FRC7MATRIX4T0, UploadGlobPoseMatrices, UpdateAloXfWorld, 0x22DE88 */
static inline void LoadProductFirst(QW x, QW y, QW z, QW pos)
{
    register QW rowX asm("vf1") = x;
    register QW rowY asm("vf2") = y;
    register QW rowZ asm("vf3") = z;
    register QW rowPos asm("vf4") = pos;
}
static inline void LoadProductSecond(QW x, QW y, QW z, QW pos)
{
    register QW rowX asm("vf5") = x;
    register QW rowY asm("vf6") = y;
    register QW rowZ asm("vf7") = z;
    register QW rowPos asm("vf8") = pos;
}
static inline void StartProduct(void)
{
    register QW firstX asm("vf1");
    register QW firstY asm("vf2");
    register QW firstZ asm("vf3");
    register QW firstPos asm("vf4");
    register QW secondX asm("vf5");
    register QW secondY asm("vf6");
    register QW secondZ asm("vf7");
    register QW secondPos asm("vf8");
    asm volatile("vcallms 0x60" : : "j"(firstX), "j"(firstY), "j"(firstZ), "j"(firstPos), "j"(secondX), "j"(secondY), "j"(secondZ), "j"(secondPos));
}
static inline void FinishProduct(QW *x, QW *y, QW *z, QW *pos)
{
    register QW rowX asm("vf5");
    register QW rowY asm("vf6");
    register QW rowZ asm("vf7");
    register QW rowPos asm("vf8");
    int status;
    asm volatile("cfc2.i %0, $vi0" : "=r"(status), "=j"(rowX), "=j"(rowY), "=j"(rowZ), "=j"(rowPos));
    *x = rowX;
    *y = rowY;
    *z = rowZ;
    *pos = rowPos;
}

/* 0x120 and 0xF0: a point through a matrix with w = 1, in place; two entries so that one point is loaded while the other runs. In: vf1 to vf4 the
   rows, the point in vf6 (0x120, "even") or vf5 (0xF0, "odd"). Out: the same register, all four lanes. 0x120 overwrites vf6, 0xF0 overwrites vf5,
   both ACC and the flags. Retail waits with vnop, not cfc2.i. TransformPoints */
static inline void LoadPointMatrix(const MATRIX4 &matrix)
{
    register QW rowX asm("vf1") = matrix.row[0];
    register QW rowY asm("vf2") = matrix.row[1];
    register QW rowZ asm("vf3") = matrix.row[2];
    register QW rowPos asm("vf4") = matrix.row[3];
}
static inline void LoadPointEven(const QW &point) { register QW even asm("vf6") = point; }
static inline void LoadPointOdd(const QW &point) { register QW odd asm("vf5") = point; }
static inline void StartPointEven(void)
{
    register QW rowX asm("vf1");
    register QW rowY asm("vf2");
    register QW rowZ asm("vf3");
    register QW rowPos asm("vf4");
    register QW even asm("vf6");
    asm volatile("vcallms 0x120" : : "j"(rowX), "j"(rowY), "j"(rowZ), "j"(rowPos), "j"(even));
}
static inline void StartPointOdd(void)
{
    register QW rowX asm("vf1");
    register QW rowY asm("vf2");
    register QW rowZ asm("vf3");
    register QW rowPos asm("vf4");
    register QW odd asm("vf5");
    asm volatile("vcallms 0xf0" : : "j"(rowX), "j"(rowY), "j"(rowZ), "j"(rowPos), "j"(odd));
}
static inline QW FinishPointEven(void)
{
    register QW even asm("vf6");
    asm volatile("vnop" : "=j"(even));
    return even;
}
static inline QW FinishPointOdd(void)
{
    register QW odd asm("vf5");
    asm volatile("vnop" : "=j"(odd));
    return odd;
}

/* 0x150: a plane's normal through the rows of a 3x3 matrix, then normalized. In: vf1 to vf3 the rows, vf5 the normal, vf4 a point of the plane.
   Out: vf5, xyz the unit normal and w its dot product with the point. Overwrites vf5, vf6 (xyz), vf7 (xyz), vf8 (x), ACC, Q and the flags.
   TransformGeom */
static inline void LoadPlaneMatrix(QW x, QW y, QW z)
{
    register QW rowX asm("vf1") = x;
    register QW rowY asm("vf2") = y;
    register QW rowZ asm("vf3") = z;
}
static inline void LoadPlaneNormal(QW normal)
{
    register QW plane asm("vf5") = normal;
}
static inline void LoadPlanePoint(QW point)
{
    register QW pos asm("vf4") = point;
}
static inline void StartPlane(void)
{
    register QW rowX asm("vf1");
    register QW rowY asm("vf2");
    register QW rowZ asm("vf3");
    register QW pos asm("vf4");
    register QW plane asm("vf5");
    asm volatile("vcallms 0x150" : : "j"(rowX), "j"(rowY), "j"(rowZ), "j"(pos), "j"(plane));
}
static inline QW FinishPlane(void)
{
    register QW plane asm("vf5");
    int status;
    asm volatile("cfc2.i %0, $vi0" : "=r"(status), "=j"(plane));
    return plane;
}

/* 0x10: one blip particle. In: vf31, vf30, vf29, vf28 the rows of a matrix, vf27 the time step (x), vf24 the velocity, vf23 the position, vf25 and
   vf26 the running maximum and minimum. Out: vf22 the velocity through the matrix (w of vf24), vf21 the position moved by it for the time step (w of
   vf23), vf25 and vf26 widened by the new position (xyz). Overwrites vf21, vf22, vf25 (xyz), vf26 (xyz), ACC and the flags. The helpers follow
   sly1-decomp's: every register that stays loaded between runs is named at each call, and the wait is apart from the stores of the results.
   source:sly1-decomp Vu0::ParticleFilter (include/vu0.h, 83f2b50d, AGPL-3.0-or-later, same maintainers): this group keeps that licence's notice.
   CblipeProjectBlipTransformAccel */
static inline void LoadBlipFrame(const MATRIX4 &matrix, QW step, QW maximum, QW minimum)
{
    register QW seconds asm("vf27") = step;
    register QW rowX asm("vf31") = matrix.row[0];
    register QW rowY asm("vf30") = matrix.row[1];
    register QW rowZ asm("vf29") = matrix.row[2];
    register QW rowPos asm("vf28") = matrix.row[3];
    register QW boundMaximum asm("vf25") = maximum;
    register QW boundMinimum asm("vf26") = minimum;
}
static inline void StartBlip(QW velocity, QW position)
{
    register QW rowX asm("vf31");
    register QW rowY asm("vf30");
    register QW rowZ asm("vf29");
    register QW rowPos asm("vf28");
    register QW seconds asm("vf27");
    register QW boundMinimum asm("vf26");
    register QW boundMaximum asm("vf25");
    register QW inVelocity asm("vf24") = velocity;
    register QW inPosition asm("vf23") = position;
    asm volatile("vcallms 0x10" : : "j"(rowX), "j"(rowY), "j"(rowZ), "j"(rowPos), "j"(seconds), "j"(boundMinimum), "j"(boundMaximum), "j"(inVelocity), "j"(inPosition));
}
/* waits for the microprogram; the value of $vi0 is always 0 and is not used */
static inline void WaitBlip(void)
{
    register QW outVelocity asm("vf22");
    register QW outPosition asm("vf21");
    int status;
    asm volatile("cfc2.i %0, $vi0" : "=r"(status), "=j"(outVelocity), "=j"(outPosition));
}
static inline void StoreBlip(QW *velocity, QW *position)
{
    register QW outVelocity asm("vf22");
    register QW outPosition asm("vf21");
    *velocity = outVelocity;
    *position = outPosition;
}
static inline void StoreBlipBounds(QW *maximum, QW *minimum)
{
    register QW boundMaximum asm("vf25");
    register QW boundMinimum asm("vf26");
    *minimum = boundMinimum;
    *maximum = boundMaximum;
}

/* 0x1C0: a sphere against the view. In: vf10 to vf12 the frustum's normals, one plane in each lane, vf13 the camera's position, vf14 (x) the MRD
   scale, vf15 the sphere's centre, vf16 (x) its radius, vf17 (x) its draw distance. Out: vf18 the centre from the camera; vf19 (x) how visible it is,
   0 outside a plane or past the distance vf14.x * vf17.x, else rising to 1 over the last 400 * vf14.x of it. Overwrites vf18, vf19, vf20,
   vf21 (xyz), vf22 (x), vf23 (x), vf24 (x), vf25 (x), vi1, vi2, ACC, I, Q and the flags. RenderGlobsetTree, RenderGlobset */
static inline void StartCull(QW scale, QW radius, QW centre, QW mrd, const QW &normalX, const QW &normalY, const QW &normalZ, const QW &camera)
{
    register QW inScale asm("vf14") = scale;
    register QW inRadius asm("vf16") = radius;
    register QW inCentre asm("vf15") = centre;
    register QW inMrd asm("vf17") = mrd;
    register QW inNormalX asm("vf10") = normalX;
    register QW inNormalY asm("vf11") = normalY;
    register QW inNormalZ asm("vf12") = normalZ;
    register QW inCamera asm("vf13") = camera;
    asm volatile("vcallms 0x1c0" : : "j"(inNormalX), "j"(inNormalY), "j"(inNormalZ), "j"(inCamera), "j"(inScale), "j"(inCentre), "j"(inRadius), "j"(inMrd));
}
/* the same start with the frustum loaded first, the three words loaded from memory (LoadWordGeneral) and the two results named as outputs of the
   vcallms: retail's order in RenderGlobset (ruled 2026-12-23) */
static inline void StartCullOrdered(const float &scale, const float &radius, QW centre, const float &mrd, const QW &normalX, const QW &normalY, const QW &normalZ, const QW &camera)
{
    register QW inNormalX asm("vf10") = normalX;
    register QW inNormalY asm("vf11") = normalY;
    register QW inNormalZ asm("vf12") = normalZ;
    register QW inCamera asm("vf13") = camera;
    register QW inScale asm("vf14") = LoadWordGeneral((const u32 *)&scale).m_q;
    register QW inCentre asm("vf15") = centre;
    register QW inRadius asm("vf16") = LoadWordGeneral((const u32 *)&radius).m_q;
    register QW inMrd asm("vf17") = LoadWordGeneral((const u32 *)&mrd).m_q;
    register QW fromCamera asm("vf18");
    register QW visible asm("vf19");
    asm volatile("vcallms 0x1c0" : "=j"(fromCamera), "=j"(visible) : "j"(inNormalX), "j"(inNormalY), "j"(inNormalZ), "j"(inCamera), "j"(inScale), "j"(inCentre), "j"(inRadius), "j"(inMrd));
}
static inline void WaitCull(void)
{
    register QW fromCamera asm("vf18");
    register QW visible asm("vf19");
    asm volatile("cfc2.i $0, $vi0" : "=j"(fromCamera), "=j"(visible));
}
static inline QW CullFromCamera(void)
{
    register QW fromCamera asm("vf18");
    return fromCamera;
}
static inline float CullVisible(void)
{
    register QW visible asm("vf19");
    return LaneX(visible);
}

#endif /* __mips__ */
#endif
