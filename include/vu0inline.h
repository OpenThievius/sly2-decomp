/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Shared helpers for VU0 macro instructions (ruled 2026-11-11, docs/build/inline-asm-helpers.md; the rules of include/ps2inline.h
   apply). Their "j" operands are VU0 registers, which GCC only allocates with the VU0 flag (config/us/vu0_regs.txt, docs/build/vu0-mmi.md):
   a function that uses them is listed there. GCC then emits the lqc2/sqc2 moves itself. C and C++. */
#ifndef SLY2_VU0INLINE_H
#define SLY2_VU0INLINE_H
#include "types.h"

/* vadd.xyzw: the lane-wise sum of two quadwords */
static inline QW VectorAdd(QW first, QW second)
{
    QW sum;
    asm("vadd.xyzw %0, %1, %2" : "=j"(sum) : "j"(first), "j"(second));
    return sum;
}

/* vsub.xyzw: the lane-wise difference */
static inline QW VectorSub(QW first, QW second)
{
    QW difference;
    asm("vsub.xyzw %0, %1, %2" : "=j"(difference) : "j"(first), "j"(second));
    return difference;
}

/* x*x + y*y + z*z in lane x. One helper, not four: vadday.x and vmaddz.x go through VU0's accumulator (ACC), which C cannot name, and
   vaddw.x builds the 1.0 the last step multiplies by (vf0 is 0,0,0,1). Retail: vmul.xyz r,v,v; vaddw.x one,vf0,vf0w; vadday.x ACC,r,ry;
   vmaddz.x r,one,rz. `v` is an input only: r is v's register when v dies there (BuildJtTargetList, CloneCloth), another one when v is
   still needed, as when it is then normalized (GoalBrain_FHandleMessage). Read the result with LaneX (include/ps2inline.h). */
static inline QW SquaredLength(QW v)
{
    QW squares, one;
    asm("vmul.xyz %0, %2, %2\n\tvaddw.x %1, $vf0, $vf0w\n\tvadday.x $ACC, %0, %0y\n\tvmaddz.x %0, %1, %0z" : "=j"(squares), "=&j"(one) : "j"(v));
    return squares;
}

/* the square root of lane x, in lane x: vsqrt writes Q, vwaitq waits for it, vaddq.x copies it out (Q, like ACC, has no C form, so the
   three stay together). With SquaredLength and LaneX it is the distance between two points (BuildJtTargetList, WakeSoWater) */
static inline QW SqrtX(QW v)
{
    QW root;
    asm("vsqrt $Q, %1x\n\tvwaitq\n\tvaddq.x %0, $vf0, $Q" : "=j"(root) : "j"(v));
    return root;
}

/* every lane of `v` times 1 / lane x of `divisor`: vdiv writes Q (vf0w is 1.0), vwaitq waits for it, vmulq.xyzw multiplies by it. Q has no C
   form, so the three stay together, as in SqrtX; nothing in retail is scheduled inside the chain. The divisor is the second input
   operand in the C but the first in the asm, as in VectorScaleX: GCC then allocates retail's registers (the divisor in the lowest). A float goes in
   through VectorFromFloat or VectorFromWord. Retail users: BuildPlainBlend, AddLaserCustomXps, PresetTarmissAccel (near misses at 6, 67 and 46: the
   chain and its operand registers match; retail's result takes the vector's register, this one the divisor's, and "0" ties make it worse). */
static inline QW ScaleByReciprocalX(QW v, QW divisor)
{
    QW scaled;
    asm("vdiv $Q, $vf0w, %1x\n\tvwaitq\n\tvmulq.xyzw %0, %2, $Q" : "=j"(scaled) : "j"(divisor), "j"(v));
    return scaled;
}

/* vmulx.xyzw: every lane of `v` times lane x of `s` (s from VectorFromFloat or QuadFromFloat for a float). The scale is the first
   input operand, as GCC then allocates retail's registers (RefOpDiv) */
static inline QW VectorScaleX(QW v, QW s)
{
    QW scaled;
    asm("vmulx.xyzw %0, %2, %1x" : "=j"(scaled) : "j"(s), "j"(v));
    return scaled;
}

/* vmul.xy: lanes x and y of `first` times those of `second`; lanes z and w of the result are not written. With SumXyInX and SqrtX it
   is the distance in the xy plane (FSeqnodeRecordDone, GoalGoto_Replan, func_00173A68, AdjustSlyNewXp) */
static inline QW VectorMultiplyXy(QW first, QW second)
{
    QW product;
    asm("vmul.xy %0, %1, %2" : "=j"(product) : "j"(first), "j"(second));
    return product;
}

/* vaddy.x: lane x plus lane y, in lane x; the other lanes of the result are not written */
static inline QW SumXyInX(QW v)
{
    QW sum;
    asm("vaddy.x %0, %1, %1y" : "=j"(sum) : "j"(v));
    return sum;
}

/* vmul.xy then vaddy.x of two vectors: x*x' + y*y' in lane x (experiment) */
static inline QW DotProductXy(QW first, QW second)
{
    QW products;
    asm("vmul.xy %0, %1, %2\n\tvaddy.x %0, %0, %0y" : "=j"(products) : "j"(first), "j"(second));
    return products;
}

/* vmul.xy then vaddy.x: x*x + y*y in lane x, the squared length in the xy plane. A pair without ACC or Q between them, allowed as one
   helper by ruling (Theo, 2026-11-12): retail has the two instructions adjacent in all four users (FSeqnodeRecordDone, GoalGoto_Replan,
   func_00173A68, AdjustSlyNewXp), and as two helpers GCC schedules a load between them (AdjustSlyNewXp: 7 with the pair split, 0
   with this). Lanes y, z and w of the result are not meaningful. */
static inline QW SquaredLengthXy(QW v)
{
    return DotProductXy(v, v);
}

/* Accumulator chains. ACC (like Q) has no C form and cannot be an asm operand, so a chain of instructions that writes ACC (vmula,
   vadda, vmadda) stays in one helper together with the instruction that reads ACC into a VU0 register (vmadd), as SquaredLength does:
   no ACC value crosses a helper boundary. Each helper is one operation of retail's vector code, never one function's sequence. */

/* a point through a 4x3 matrix given as rows: row0 * v.x + row1 * v.y + row2 * v.z + row3 in xyz (vmulax, vmadday, vmaddaz through
   ACC, then vmaddw with vf0's w = 1). Lane w of the result is not written: it keeps what its register held (GCC's choice, as in
   retail, where it is a new register, or that of v or of a row whose value dies there). The rows come first in the operand list, as in
   TransformVector: GCC then allocates retail's registers (ConstructRopeSim 8 to 0 and func_001BCAC0 stays 0; func_001681F8 136 to 128,
   func_001CC5E8 70 to 69, func_00203E08 35 to 31). func_00169198, func_001CC5E8, BuildLaserBeams */
static inline QW TransformPoint(QW v, QW row0, QW row1, QW row2, QW row3)
{
    QW point;
    asm("vmulax.xyz $ACC, %1, %5x\n\tvmadday.xyz $ACC, %2, %5y\n\tvmaddaz.xyz $ACC, %3, %5z\n\tvmaddw.xyz %0, %4, $vf0w"
        : "=j"(point)
        : "j"(row0), "j"(row1), "j"(row2), "j"(row3), "j"(v));
    return point;
}

/* vsub.xyzw of vf0 from itself: the zero vector in a VU0 register, where plain C gives por or a constant-pool load. Retail starts
   an accumulator pair with it (EvaluateAcsb, PostVehicleLoad, UpdateGuardSensor) */
static inline QW VectorZero(void)
{
    QW zero;
    asm("vsub.xyzw %0, $vf0, $vf0" : "=j"(zero));
    return zero;
}

/* a + b * s.x in every lane: vadda.xyzw puts vf0 + a in ACC, vmaddx.xyzw adds b * s.x. As vf0 is (0, 0, 0, 1), lane w also gains 1.
   The vadda operands are written a, vf0: ps2eeas encodes that text as retail's vadda ACC, vf0, a (StartNextSeqnodeRecord,
   GoalBrain_FHandleMessage, SetJtState) */
static inline QW ScaleAddX(QW a, QW b, QW s)
{
    QW sum;
    asm("vadda.xyzw $ACC, %1, $vf0\n\tvmaddx.xyzw %0, %2, %3x" : "=j"(sum) : "j"(a), "j"(b), "j"(s));
    return sum;
}

/* a + b * sb.x + c * sc.x in every lane: vadda.xyzw puts vf0 + a in ACC, vmaddax.xyzw adds b * sb.x, vmaddx.xyzw adds c * sc.x (w gains 1 from
   vf0). PxpFindJtBestEdge, UpdateVehicle: both give retail's three instructions and vf numbers; sb and sc go through one VU_SCALE slot, sb first */
static inline QW ScaleAddTwoX(QW a, QW b, QW sb, QW c, QW sc)
{
    QW sum;
    asm("vadda.xyzw $ACC, %1, $vf0\n\tvmaddax.xyzw $ACC, %2, %3x\n\tvmaddx.xyzw %0, %4, %5x" : "=j"(sum) : "j"(a), "j"(b), "j"(sb), "j"(c), "j"(sc));
    return sum;
}

/* qmtc2.ni: a float's bits into lane x of a VU0 register; GCC moves the float to a general register itself (mfc1) first
   (RefOpDiv, UpdateWipe) */
static inline QW VectorFromFloat(float value)
{
    QW quad;
    asm("qmtc2.ni %1, %0" : "=j"(quad) : "r"(value));
    return quad;
}

/* VectorFromFloat with the quadword as a member of a struct: GCC then keeps a stack home for the VU temporary (two sqc2 of the scale at 0x10($sp)
   and a frame 0x10 larger, retail's, where a bare QW result gets none: MarkSoContactsSphereSphere 14 to 0). Same qmtc2.ni, no constructor call
   (retail does not call VU_FLOAT's here); read the quadword through .m_q */
struct VectorHolder { QW m_q; };
static inline VectorHolder VectorHolderFromFloat(float value)
{
    VectorHolder holder;
    asm("qmtc2.ni %1, %0" : "=j"(holder.m_q) : "r"(value));
    return holder;
}

/* VectorFromWord with the quadword as a struct member (see VectorHolderFromFloat): retail loads the float with lw straight into a general register and
   moves it with qmtc2.ni into a holder that has a stack home (DecomposeRotateMatrix, LoadMatrixFromPosRotScale) */
static inline VectorHolder VectorHolderFromWord(u32 word)
{
    VectorHolder holder;
    asm("qmtc2.ni %1, %0" : "=j"(holder.m_q) : "r"(word));
    return holder;
}

/* qmtc2.ni from a 32-bit word: retail loads a float with lw straight into a general register and moves it to lane x
   (VectorFromWord(*(u32 *)&value)), where VectorFromFloat gives lwc1 and mfc1 (StartNextSeqnodeRecord, GoalAnimLeap_SetState) */
static inline QW VectorFromWord(u32 word)
{
    QW quad;
    asm("qmtc2.ni %1, %0" : "=j"(quad) : "r"(word));
    return quad;
}

/* vmax.xyz / vmini.xyz: per-lane maximum or minimum of x, y and z; lane w keeps the destination register's previous contents, so the result is
   only read through xyz. A box built from two points is a VectorMaxXyz and a VectorMiniXyz over them (FMatchJtXmg, CobstacleFindPathzoneBox,
   bevy_camera_follow_push_out) */
static inline QW VectorMaxXyz(QW first, QW second)
{
    QW maximum;
    asm("vmax.xyz %0, %1, %2" : "=j"(maximum) : "j"(first), "j"(second));
    return maximum;
}

static inline QW VectorMiniXyz(QW first, QW second)
{
    QW minimum;
    asm("vmini.xyz %0, %1, %2" : "=j"(minimum) : "j"(first), "j"(second));
    return minimum;
}

/* the three rows of a 3x3 matrix each dotted with `v`, in lanes xyz (row0 . v, row1 . v, row2 . v): a matrix applied transposed. vmul x3, vmaxw for a
   vector of ones, then vadday/vmaddz, vaddax/vmaddz and vaddax/vmaddy through ACC. The products are early-clobber (retail keeps them in
   registers apart from the rows). Retail has the block in func_001B5990 and 13 more functions (CalculateTnCrv, UpdateJtBalance, UpdateTankFov, ...) */
static inline QW RowDots(QW row0, QW row1, QW row2, QW v)
{
    QW result, ones, product0, product1, product2;
    asm("vmul.xyzw %2, %5, %8\n\tvmaxw.xyzw %1, $vf0, $vf0w\n\tvmul.xyzw %3, %6, %8\n\tvmul.xyzw %4, %7, %8\n\t"
        "vadday.x $ACC, %2, %2y\n\tvmaddz.x %0, %1, %2z\n\tvaddax.y $ACC, %3, %3x\n\tvmaddz.y %0, %1, %3z\n\t"
        "vaddax.z $ACC, %4, %4x\n\tvmaddy.z %0, %1, %4y"
        : "=j"(result), "=&j"(ones), "=&j"(product0), "=&j"(product1), "=&j"(product2)
        : "j"(row0), "j"(row1), "j"(row2), "j"(v));
    return result;
}

/* x*x' + y*y' + z*z' of two vectors in lane x: SquaredLength with two operands, the same four instructions through ACC (AddStepCustomXps,
   FillDzgDz, UpdateBombCustomXps, func_001B6DA8, func_0021BD18, func_001467A0). Read the result with LaneX, or VectorWordX for a store */
static inline QW DotProduct(QW first, QW second)
{
    QW products, one;
    asm("vmul.xyz %0, %2, %3\n\tvaddw.x %1, $vf0, $vf0w\n\tvadday.x $ACC, %0, %0y\n\tvmaddz.x %0, %1, %0z" : "=j"(products), "=&j"(one) : "j"(first), "j"(second));
    return products;
}

/* the cross product of two vectors in xyz: vopmula.xyz fills ACC, vopmsub.xyz reads it, so the pair stays in one asm (Obstacle_SetConvexHull,
   func_001F6C08). The second operand is read by both instructions */
static inline QW CrossProduct(QW first, QW second)
{
    QW product;
    asm("vopmula.xyz $ACC, %1, %2\n\tvopmsub.xyz %0, %2, %1" : "=j"(product) : "j"(first), "j"(second));
    return product;
}

/* v rotated by three rows, no translation: vmulax.xyz, vmadday.xyz, vmaddz.xyz (TransformPoint is the four-row form that ends in vmaddaz and
   vmaddw). Rows come first so GCC allocates retail's registers (bevy_player_p25_1375d0, GoalAnim_FHandleMessage, ChooseEmitVelocity) */
static inline QW TransformVector(QW v, QW row0, QW row1, QW row2)
{
    QW out;
    asm("vmulax.xyz $ACC, %2, %1x\n\tvmadday.xyz $ACC, %3, %1y\n\tvmaddz.xyz %0, %4, %1z" : "=j"(out) : "j"(v), "j"(row0), "j"(row1), "j"(row2));
    return out;
}

/* a * scaleA.x + b * scaleB.x: vmulax.xyzw then vmaddx.xyzw through ACC, the two-scalar blend (SetRopeSimLength, PresetTarmissAccel); ScaleAddX is
   the form that adds onto vf0 */
static inline QW BlendX(QW scaleA, QW a, QW scaleB, QW b)
{
    QW sum;
    asm("vmulax.xyzw $ACC, %2, %1x\n\tvmaddx.xyzw %0, %4, %3x" : "=j"(sum) : "j"(scaleA), "j"(a), "j"(scaleB), "j"(b));
    return sum;
}

/* qmfc2.ni: lane x of a VU0 register as a 32-bit word in a general register, for a store (retail: qmfc2.ni then sw). A (u32) cast of a QW adds
   dsll32 and dsra32 (FillDzgDz, UpdateBombCustomXps, LoadJumpAnim) */
static inline u32 VectorWordX(QW v)
{
    u32 word;
    asm("qmfc2.ni %0, %1" : "=r"(word) : "j"(v));
    return word;
}

/* lane x of a VU product as a float, the qmfc2 the compiler's: "*r" hides the letter from regclass, so the product keeps its "=j" class
   (a VU register, stored with sqc2) and reload brings it to a GPR for the mtc1 (unit vu0 in sched2: it waits for a ready sqc2).
   LaneX's "r" makes the product TI_REGS, which puts it in a GPR (MarkSoContactsSphereBsp, AddLightToBspRegions) */
static inline float LaneXMoved(QW v)
{
    float f;
    asm("mtc1 %1, %0" : "=f"(f) : "*r"(v));
    return f;
}

/* qmtc2.ni from a 128-bit value already in a general register (retail copies the argument with por and moves the quad from there): a QW
   operand is "r" like VectorFromWord's word, but GCC keeps the whole quadword in the general register (AddSphereToRenderTree, UpdateCmMat4) */
static inline QW VectorFromQuad(QW quad)
{
    QW vector;
    asm("qmtc2.ni %1, %0" : "=j"(vector) : "r"(quad));
    return vector;
}

/* lw into a holder: the word in the low 32 bits of a quadword, the upper bits whatever the register held, as QuadFromFloat does with mfc1.
   "=*r" hides the letter from regclass (as LaneXMoved's input), so the holder keeps the VU class its users give it: across a call it lives
   in its stack home and reload writes the loaded register there with sq (retail: lw $v1; sq $v1,0x20($sp); lq/sq copy; lqc2 after the
   call, bevy_player_p25_1375d0 16 to 4, func_001457A8). VectorHolderFromWord is the form with qmtc2.ni and sqc2 */
static inline VectorHolder VectorHolderLoadWord(const u32 *word)
{
    VectorHolder holder;
    asm("lw %0, %1" : "=*r"(holder.m_q) : "m"(*word));
    return holder;
}

/* qmfc2.ni of a full quadword into a general register, for an sq or a por (retail: qmfc2.ni then sq); VectorWordX is the 32-bit form
   (UpdateCmMat4) */
static inline QW GeneralFromVector(QW vector)
{
    QW general;
    asm("qmfc2.ni %0, %1" : "=r"(general) : "j"(vector));
    return general;
}

#endif
