/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Shared helpers for VU0 macro instructions (ruled 2026-11-11, docs/build/inline-asm-helpers.md; the rules of include/ps2inline.h
   apply). Their "j" operands are VU0 registers, which GCC only allocates with the VU0 flag (config/us/vu0_regs.txt, docs/build/vu0-mmi.md):
   a function that uses them is listed there. GCC then emits the lqc2/sqc2 moves itself. C and C++. */
#ifndef SLY2_VU0INLINE_H
#define SLY2_VU0INLINE_H
#include "types.h"
#ifdef __mips__ /* the PS2 build: the helpers below; a host (no __mips__) gets their plain C forms after the #else */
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

/* VectorSub of two operands read through references: the same vsub.xyzw. A reference takes the operand's address, so a vector parameter
   gets its stack slot when it is declared and not at reload, in pseudo order (FCalculateMuzzleVelocity: retail has target at 0x30, origin
   at 0x40; by value reload gave the reverse). Not for general use: a by-value operand is the default. Ruled 2026-12-21 */
static inline QW VectorSubByReference(const QW &first, const QW &second)
{
    return VectorSub(first, second);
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
   input operand, as GCC then allocates retail's registers (DivideScriptValues) */
static inline QW VectorScaleX(QW v, QW s)
{
    QW scaled;
    asm("vmulx.xyzw %0, %2, %1x" : "=j"(scaled) : "j"(s), "j"(v));
    return scaled;
}

/* VectorScaleX with the vector taken by address (the VectorSubByReference kind: docs/contributing/exceptions.md), where retail loads
   the vector at the use */
static inline QW VectorScaleXByReference(const QW &v, QW s)
{
    return VectorScaleX(v, s);
}

/* vmul.xy: lanes x and y of `first` times those of `second`; lanes z and w of the result are not written. With SumXyInX and SqrtX it
   is the distance in the xy plane (FSeqnodeRecordDone, GoalGoto_Replan, UpdateGuardSpawner, AdjustSlyNewXp) */
static inline QW VectorMultiplyXy(QW first, QW second)
{
    QW product;
    asm("vmul.xy %0, %1, %2" : "=j"(product) : "j"(first), "j"(second));
    return product;
}

/* Multiply the xyz lanes; the w lane is not written. */
static inline QW VectorMultiplyXyz(QW first, QW second)
{
    QW product;
    asm("vmul.xyz %0, %1, %2" : "=j"(product) : "j"(first), "j"(second));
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
   UpdateGuardSpawner, AdjustSlyNewXp), and as two helpers GCC schedules a load between them (AdjustSlyNewXp: 7 with the pair split, 0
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
   TransformVector: GCC then allocates retail's registers (ConstructRopeSim 8 to 0 and NCheckObstacleSpanInPathzone stays 0; func_001681F8 136 to 128,
   Carry_InitReach 70 to 69, func_00203E08 35 to 31). RenderGlobsetRtalo, Carry_InitReach, BuildLaserBeams */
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

/* ScaleAddX with the scale before b in the operand list (the same two instructions). reload serves operands in list order, so the order decides which of
   the two takes which register; a user takes the form whose registers match (SetJtState, GoalPartnerFollow_UpdateFollowCrv, AccelSoTowardPosSpring) */
static inline QW ScaleAddXScaleFirst(QW a, QW b, QW s)
{
    QW sum;
    asm("vadda.xyzw $ACC, %1, $vf0\n\tvmaddx.xyzw %0, %3, %2x" : "=j"(sum) : "j"(a), "j"(s), "j"(b));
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
   (DivideScriptValues, UpdateWipe) */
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

/* VectorFromFloats3 (ps2inline.h) into a holder, as VectorHolderFromFloat is to VectorFromFloat: retail keeps a stack home for the packed vector
   (the dead sq at 0x40($sp) of MatchSoXfMotion). Ruled 2026-12-22 */
static inline VectorHolder VectorHolderFromFloats3(float x, float y, float z)
{
    VectorHolder holder;
    u32 word;
    asm("mfc1 %0, %2\n\tmfc1 %1, %3\n\tpextlw %0, %1, %0\n\tmfc1 %1, %4\n\tpcpyld %0, %1, %0" : "=&r"(holder.m_q), "=&r"(word) : "f"(x), "f"(y), "f"(z));
    return holder;
}

/* 1 in all four lanes: vmaxw of vf0 w */
static inline QW VectorOnes(void)
{
    QW ones;
    asm("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(ones));
    return ones;
}

/* four planes against one sphere: first * point.x + second * point.y + third * point.z - ones * radius.x in each lane, and the MAC flags of
   that result (vi17: sign bits 0xF0, zero bits 0x0F). One helper, as the ACC chain and the flags are both hidden state. Ruled 2026-12-22 */
static inline int SphereMacFlags(QW first, QW second, QW third, QW ones, QW point, QW radius)
{
    int flags;
    asm("vmulax.xyzw $ACC, %1, %5x\n\tvmadday.xyzw $ACC, %2, %5y\n\tvmaddaz.xyzw $ACC, %3, %5z\n\tvmsubax.xyzw $ACC, %4, %6x\n\t"
        "vnop\n\tvnop\n\tvnop\n\tvnop\n\tcfc2.ni %0, $vi17"
        : "=r"(flags) : "j"(first), "j"(second), "j"(third), "j"(ones), "j"(point), "j"(radius));
    return flags;
}

/* VectorFromWord with the quadword as a struct member (see VectorHolderFromFloat): retail loads the float with lw straight into a general register and
   moves it with qmtc2.ni into a holder that has a stack home (DecomposeRotateMatrix, LoadMatrixFromPosRotScale) */
static inline VectorHolder VectorHolderFromWord(u32 word)
{
    VectorHolder holder;
    asm("qmtc2.ni %1, %0" : "=j"(holder.m_q) : "r"(word));
    return holder;
}

/* qmtc2.ni from a float read through its address (by reference): "V" keeps the operand a MEM through expand, reload then loads it for "r"
   and reuses the address register when it dies there (retail: lw $s0,0x14($s0); qmtc2.ni $s0,$vf2 in GetJtPipeCpdefi), where
   VectorHolderFromWord(*(u32 *)&value) gives a fresh pseudo ($v0). Only where retail loads through the dying address register (ruled
   2026-12-10, AGENTS.md; docs/build/inline-asm-helpers.md) */
static inline VectorHolder VectorHolderFromMemory(const float &value)
{
    VectorHolder holder;
    asm("qmtc2.ni %1, %0" : "=j"(holder.m_q) : "rV"(value));
    return holder;
}

/* VectorHolderFromMemory with the float passed by value: "V" still keeps a float that lives in memory there until reload, without the
   reference that forces one into memory (ruled 2026-12-22; UpdateWrMatrixes, AddGadgetBurstWkr) */
static inline VectorHolder VectorHolderFromValue(float value)
{
    VectorHolder holder;
    asm("qmtc2.ni %1, %0" : "=j"(holder.m_q) : "rV"(value));
    return holder;
}

/* VectorHolderFromMemory without the holder: the quadword has no stack slot (ruled 2026-12-22; UpdateVehicleAi, CalculateJtHangAccel) */
static inline QW VectorFromMemory(const float &value)
{
    QW quad;
    asm("qmtc2.ni %1, %0" : "=j"(quad) : "rV"(value));
    return quad;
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
   registers apart from the rows). Retail has the block in UpdateMurrayFocus and 13 more functions (ComputeCameraZoneRailCoordinates, UpdateJtBalance, UpdateTankFov, ...) */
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
   FillDzgDz, UpdateBombCustomXps, SetMurrayFlopState, PostFragileLoad, GoalPartnerAttackSly_Update). Read the result with LaneX, or VectorWordX for a store. */
static inline QW DotProduct(QW first, QW second)
{
    QW products, one;
    asm("vmul.xyz %0, %2, %3\n\tvaddw.x %1, $vf0, $vf0w\n\tvadday.x $ACC, %0, %0y\n\tvmaddz.x %0, %1, %0z" : "=j"(products), "=&j"(one) : "j"(first), "j"(second));
    return products;
}

/* DotProduct with no early clobber on the vector of ones, which may then share a register with an operand: only the first instruction reads them,
   and retail overlaps them (FindCrvClosestPointAll). A second helper because DotProduct's own users need the early clobber (PrepareSwGroup);
   ruled 2026-12-22 */
static inline QW DotProductSharingOnes(QW first, QW second)
{
    QW products, one;
    asm("vmul.xyz %0, %2, %3\n\tvaddw.x %1, $vf0, $vf0w\n\tvadday.x $ACC, %0, %0y\n\tvmaddz.x %0, %1, %0z" : "=j"(products), "=j"(one) : "j"(first), "j"(second));
    return products;
}

/* DotProduct of two operands read through references: the same instructions, the operands' stack slots as for VectorSubByReference */
static inline QW DotProductByReference(const QW &first, const QW &second)
{
    return DotProduct(first, second);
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

/* TransformVector with the rows first in the operand list (the same three instructions). local-alloc ties the output to the first input operand that dies in
   the insn, so the order decides which value shares the output's register: with `v` first the third product takes `v`'s register, with the rows first it takes
   the first row's, as retail does where that row dies in the third product. Neither order is better in general: a user takes the one whose registers match
   (0x11B720, 0x1426E8) */
static inline QW TransformVectorRowsFirst(QW v, QW row0, QW row1, QW row2)
{
    QW out;
    asm("vmulax.xyz $ACC, %1, %4x\n\tvmadday.xyz $ACC, %2, %4y\n\tvmaddz.xyz %0, %3, %4z" : "=j"(out) : "j"(row0), "j"(row1), "j"(row2), "j"(v));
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
   call, bevy_player_p25_1375d0 16 to 4, GoalPartnerFollow_UpdateFollowCrv). VectorHolderFromWord is the form with qmtc2.ni and sqc2 */
static inline VectorHolder VectorHolderLoadWord(const u32 *word)
{
    VectorHolder holder;
    asm("lw %0, %1" : "=*r"(holder.m_q) : "m"(*word));
    return holder;
}

/* lw into a holder that lives in a general register: VectorHolderLoadWord with a plain "=r", so the holder prefers the general class and the
   qmtc2.ni to the VU register is the compiler's own move. The operand names the word as a member of a structure, as retail's schedule treats it
   (a load GCC may move across stores through scalar pointers). Ruled 2026-12-23, RenderGlobset (StartCullOrdered, include/microprograms.h) */
struct WORDMEMBER { u32 word; };
static inline VectorHolder LoadWordGeneral(const u32 *word)
{
    VectorHolder holder;
    asm("lw %0, %1" : "=r"(holder.m_q) : "m"(((const struct WORDMEMBER *)word)->word));
    return holder;
}

/* lane 0 (x) as a float held in a general register: qmfc2.ni only, the mtc1 left to GCC, the qmfc2 twin of LaneZInGeneralRegister and
   LaneYInGeneralRegister (include/ps2inline.h). The float then lives in a general register through a compare and into a following
   VectorHolderFromFloat without an mfc1 in between (RadBetweenVectors). Ruled 2026-12-21 */
static inline float LaneXInGeneralRegister(QW v)
{
    float x;
    asm("qmfc2.ni %0, %1" : "=r"(x) : "j"(v));
    return x;
}

/* sw of lane 0 (x) of a VU register straight to memory: a 32-bit store of the vector's low word, with no qmfc2.ni of a separate
   register first (BuildXfLocalMatrix writes one word of a row and keeps the rest). Ruled 2026-12-22 */
static inline void StoreLaneXWord(void *address, QW v)
{
    asm("sw %1, %0" : "=m"(*(u32 *)address) : "r"(v));
}

/* StoreLaneXWord with "*r" on the vector (LaneXMoved's input): the letter is hidden from regclass, so the value keeps its VU class and reload
   brings it to the general register at the store (FJtStuck). Ruled 2026-12-22 */
static inline void StoreLaneXWordMoved(void *address, QW v)
{
    asm("sw %1, %0" : "=m"(*(u32 *)address) : "*r"(v));
}

/* qmfc2.ni of a full quadword into a general register, for an sq or a por (retail: qmfc2.ni then sq); VectorWordX is the 32-bit form
   (UpdateCmMat4) */
static inline QW GeneralFromVector(QW vector)
{
    QW general;
    asm("qmfc2.ni %0, %1" : "=r"(general) : "j"(vector));
    return general;
}

/* mfc1 of a float into a holder: the twin of VectorHolderLoadWord for a value retail has in an FP register (mfc1 straight into the general
   register the holder lives in, then its stack home across a call). "=*r" hides the letter from regclass as in VectorHolderLoadWord, so the
   holder keeps the VU class its users give it. One instruction (ruled 2026-12-12, docs/contributing/exceptions.md): PresetBentleyAccel
   0x135940 (the scale -D_FLT_002BC990 read by a vmulx after the call) and AccelSoTowardPosSpring 0x1F5E10 */
static inline VectorHolder VectorHolderMoveFloat(float value)
{
    VectorHolder holder;
    asm("mfc1 %0, %1" : "=*r"(holder.m_q) : "f"(value));
    return holder;
}

/* DotProduct of x, y and z and the qmfc2.ni of its lane x in one helper (an ACC chain stays one helper, as for DotProduct): the product is
   stored as a word, retail's vmul.xyz, vaddw.x, vadday.x, vmaddz.x then qmfc2.ni and sw. With DotProduct and VectorWordX as two asms sched1
   sees the sw ready a cycle later than the three lwc1 of the normal and orders it after them (BuildPlane 0x119308: 0 of 108 statement orders
   match with the two helpers, 3 of 108 with this one). Ruled 2026-12-12, docs/contributing/exceptions.md */
static inline u32 DotProductWord(QW first, QW second)
{
    QW products, one;
    u32 word;
    asm("vmul.xyz %0, %3, %4\n\tvaddw.x %1, $vf0, $vf0w\n\tvadday.x $ACC, %0, %0y\n\tvmaddz.x %0, %1, %0z\n\tqmfc2.ni %2, %0"
        : "=j"(products), "=&j"(one), "=r"(word)
        : "j"(first), "j"(second));
    return word;
}

/* vmove.xyzw: a VU0 register copy. A plain `QW b = a;` is folded away; retail keeps the copy in 29 functions (FindClosestPointOnLine) */
static inline QW VectorCopy(QW v)
{
    QW copy;
    asm("vmove.xyzw %0, %1" : "=j"(copy) : "j"(v));
    return copy;
}

/* Lane inserts, vadd<from>.<to> d, $vf0, s: lane <to> of `into` becomes lane <from> of `from`, its other lanes stay. One instruction each; retail
   uses them to transpose and build rows (InvertMatrix3 0x11B340, 0x11B480, 0x11C318) */
static inline QW InsertLaneXIntoY(QW into, QW from)
{
    QW result;
    asm("vaddx.y %0, $vf0, %2x" : "=j"(result) : "0"(into), "j"(from));
    return result;
}

static inline QW InsertLaneXIntoZ(QW into, QW from)
{
    QW result;
    asm("vaddx.z %0, $vf0, %2x" : "=j"(result) : "0"(into), "j"(from));
    return result;
}

static inline QW InsertLaneYIntoX(QW into, QW from)
{
    QW result;
    asm("vaddy.x %0, $vf0, %2y" : "=j"(result) : "0"(into), "j"(from));
    return result;
}

static inline QW InsertLaneYIntoZ(QW into, QW from)
{
    QW result;
    asm("vaddy.z %0, $vf0, %2y" : "=j"(result) : "0"(into), "j"(from));
    return result;
}

static inline QW InsertLaneZIntoX(QW into, QW from)
{
    QW result;
    asm("vaddz.x %0, $vf0, %2z" : "=j"(result) : "0"(into), "j"(from));
    return result;
}

static inline QW InsertLaneZIntoY(QW into, QW from)
{
    QW result;
    asm("vaddz.y %0, $vf0, %2z" : "=j"(result) : "0"(into), "j"(from));
    return result;
}

/* vsub.w d, $vf0, $vf0: lane w cleared, x, y, z kept (0x11B480, 0x11C318) */
static inline QW VectorClearW(QW v)
{
    QW result;
    asm("vsub.w %0, $vf0, $vf0" : "=j"(result) : "0"(v));
    return result;
}

/* lane w = x + y + z of the same vector, x, y, z kept: one chain through ACC (InvertMatrix3 0x11B340 and 0x11C318, the determinant) */
static inline QW SumXyzInW(QW v)
{
    QW result;
    asm("vmulax.w $ACC, $vf0, %1x\n\tvmadday.w $ACC, $vf0, %1y\n\tvmaddz.w %0, $vf0, %1z" : "=j"(result) : "0"(v));
    return result;
}

/* a * sa.x + b * sb.x + c * sc.x in every lane, no vf0 base: vmulax, vmaddax, vmaddx through ACC (9 retail functions, 0x117308 and
   0x185310 among them). BlendX is the two-term form, ScaleAddTwoX the form that adds onto vf0 */
static inline QW BlendThreeX(QW sa, QW a, QW sb, QW b, QW sc, QW c)
{
    QW sum;
    asm("vmulax.xyzw $ACC, %2, %1x\n\tvmaddax.xyzw $ACC, %4, %3x\n\tvmaddx.xyzw %0, %6, %5x" : "=j"(sum) : "j"(sa), "j"(a), "j"(sb), "j"(b), "j"(sc), "j"(c));
    return sum;
}

/* BlendThreeX with the scales in lane y, and in lane z (MatMulMatTransMat 0x11BC00: rows 1 and 2 of a transposed 3x3 product); the vectors
   come first in the operand list, as in TransformVectorRowsFirst */
static inline QW BlendThreeY(QW sa, QW a, QW sb, QW b, QW sc, QW c)
{
    QW sum;
    asm("vmulay.xyzw $ACC, %1, %4y\n\tvmadday.xyzw $ACC, %2, %5y\n\tvmaddy.xyzw %0, %3, %6y" : "=j"(sum) : "j"(a), "j"(b), "j"(c), "j"(sa), "j"(sb), "j"(sc));
    return sum;
}
static inline QW BlendThreeZ(QW sa, QW a, QW sb, QW b, QW sc, QW c)
{
    QW sum;
    asm("vmulaz.xyzw $ACC, %1, %4z\n\tvmaddaz.xyzw $ACC, %2, %5z\n\tvmaddz.xyzw %0, %3, %6z" : "=j"(sum) : "j"(a), "j"(b), "j"(c), "j"(sa), "j"(sb), "j"(sc));
    return sum;
}

/* v.x * row0 + v.y * row1 + v.z * row2 + v.w * row3 in every lane: a four-lane vector through a 4x4 matrix given as rows, no vf0 (0x11C1A8) */
static inline QW TransformVector4(QW v, QW row0, QW row1, QW row2, QW row3)
{
    QW product;
    asm("vmulax.xyzw $ACC, %1, %5x\n\tvmadday.xyzw $ACC, %2, %5y\n\tvmaddaz.xyzw $ACC, %3, %5z\n\tvmaddw.xyzw %0, %4, %5w"
        : "=j"(product)
        : "j"(row0), "j"(row1), "j"(row2), "j"(row3), "j"(v));
    return product;
}

/* the four-term blend of the same shape (3 retail functions: 0x117120, 0x11E7C8, 0x21CB18) */
static inline QW BlendFourX(QW sa, QW a, QW sb, QW b, QW sc, QW c, QW sd, QW d)
{
    QW sum;
    asm("vmulax.xyzw $ACC, %2, %1x\n\tvmaddax.xyzw $ACC, %4, %3x\n\tvmaddax.xyzw $ACC, %6, %5x\n\tvmaddx.xyzw %0, %8, %7x"
        : "=j"(sum) : "j"(sa), "j"(a), "j"(sb), "j"(b), "j"(sc), "j"(c), "j"(sd), "j"(d));
    return sum;
}

/* The negated vector, the zero and the subtraction in one statement so that it is not merged with another zero. One user,
   ClsgClipEdgeToObstacle (ruled 2026-12-25). */
static inline QW VectorNegate(QW v)
{
    QW result;
    asm("vsub.xyzw %0, $vf0, $vf0\n\tvsub.xyzw %0, %0, %1" : "=&j"(result) : "j"(v));
    return result;
}

#else /* !__mips__ */
/* Host forms (a port's build: 64-bit, no __mips__). Plain C with the same names and results, never compiled into the PS2 image. A QW holds
   four floats, lane x in bits 0-31 up to lane w in bits 96-127, as in a VU0 register; the host reads them with shifts, whatever its byte order.
   vf0 is (0, 0, 0, 1). ACC and Q are locals here. A lane an instruction does not write keeps, on the PS2, whatever its destination register
   held (GCC's choice): the host takes it from the first QW operand and the callers never read it. A float or word moved in with qmtc2.ni
   (or lw) puts it in lane x; the other lanes, the rest of the general register on the PS2, are 0. Arithmetic is the host's IEEE single
   precision, each product rounded before its sum (VU0's multiply-adds are not fused): VU0 has no denormals, infinities or NaNs, clamps
   overflow to the largest float and rounds toward zero, so the lowest bit can differ, and a division by 0 gives an infinity here where
   VU0 gives the largest float. */

typedef struct HostVector4
{
    float lane[4]; /* x, y, z, w */
} HostVector4;

static inline HostVector4 HostVectorFromQuad(QW quad)
{
    HostVector4 vector;
    int index;
    for (index = 0; index < 4; index++)
    {
        u32 bits = (u32)((u128)quad >> (32 * index));
        __builtin_memcpy(&vector.lane[index], &bits, sizeof(bits));
    }
    return vector;
}

static inline QW HostQuadFromVector(HostVector4 vector)
{
    u128 quad = 0;
    int index;
    for (index = 0; index < 4; index++)
    {
        u32 bits;
        __builtin_memcpy(&bits, &vector.lane[index], sizeof(bits));
        quad |= (u128)bits << (32 * index);
    }
    return (QW)quad;
}

/* a 32-bit word in lane x, the other lanes 0 */
static inline QW HostQuadFromLowWord(u32 word)
{
    return (QW)(u128)word;
}

/* vadd.xyzw: the lane-wise sum */
static inline QW VectorAdd(QW first, QW second)
{
    HostVector4 a = HostVectorFromQuad(first), b = HostVectorFromQuad(second);
    int index;
    for (index = 0; index < 4; index++)
        a.lane[index] = a.lane[index] + b.lane[index];
    return HostQuadFromVector(a);
}

/* the negated vector */
static inline QW VectorNegate(QW vector)
{
    HostVector4 a = HostVectorFromQuad(vector);
    int index;
    for (index = 0; index < 4; index++)
        a.lane[index] = 0.0f - a.lane[index];
    return HostQuadFromVector(a);
}

/* vsub.xyzw: the lane-wise difference */
static inline QW VectorSub(QW first, QW second)
{
    HostVector4 a = HostVectorFromQuad(first), b = HostVectorFromQuad(second);
    int index;
    for (index = 0; index < 4; index++)
        a.lane[index] = a.lane[index] - b.lane[index];
    return HostQuadFromVector(a);
}

static inline QW VectorSubByReference(const QW &first, const QW &second)
{
    return VectorSub(first, second);
}

/* x*x + y*y + z*z in lane x, summed (x*x + y*y) + z*z as ACC does; lanes y and z hold y*y and z*z, w is v's */
static inline QW SquaredLength(QW v)
{
    HostVector4 a = HostVectorFromQuad(v);
    float squareX = a.lane[0] * a.lane[0], squareY = a.lane[1] * a.lane[1], squareZ = a.lane[2] * a.lane[2];
    float accumulator = squareX + squareY;
    a.lane[0] = accumulator + squareZ;
    a.lane[1] = squareY;
    a.lane[2] = squareZ;
    return HostQuadFromVector(a);
}

/* the square root of lane x in lane x. VU0's vsqrt takes the root of the magnitude (a negative input sets a flag, never a NaN), so the host
   takes the root of |x| too. Lanes y, z, w are v's */
static inline QW SqrtX(QW v)
{
    HostVector4 a = HostVectorFromQuad(v);
    a.lane[0] = __builtin_sqrtf(__builtin_fabsf(a.lane[0]));
    return HostQuadFromVector(a);
}

/* every lane of v times Q = 1 / divisor.x */
static inline QW ScaleByReciprocalX(QW v, QW divisor)
{
    HostVector4 a = HostVectorFromQuad(v);
    float quotient = 1.0f / HostVectorFromQuad(divisor).lane[0];
    int index;
    for (index = 0; index < 4; index++)
        a.lane[index] = a.lane[index] * quotient;
    return HostQuadFromVector(a);
}

/* every lane of v times s.x */
static inline QW VectorScaleX(QW v, QW s)
{
    HostVector4 a = HostVectorFromQuad(v);
    float scale = HostVectorFromQuad(s).lane[0];
    int index;
    for (index = 0; index < 4; index++)
        a.lane[index] = a.lane[index] * scale;
    return HostQuadFromVector(a);
}

static inline QW VectorScaleXByReference(const QW &v, QW s)
{
    return VectorScaleX(v, s);
}

/* lanes x and y of first times those of second; z and w are first's */
static inline QW VectorMultiplyXy(QW first, QW second)
{
    HostVector4 a = HostVectorFromQuad(first), b = HostVectorFromQuad(second);
    a.lane[0] = a.lane[0] * b.lane[0];
    a.lane[1] = a.lane[1] * b.lane[1];
    return HostQuadFromVector(a);
}

/* lane x plus lane y in lane x; y, z and w are v's */
static inline QW SumXyInX(QW v)
{
    HostVector4 a = HostVectorFromQuad(v);
    a.lane[0] = a.lane[0] + a.lane[1];
    return HostQuadFromVector(a);
}

/* x*x' + y*y' in lane x; lane y holds y*y', z and w are first's */
static inline QW DotProductXy(QW first, QW second)
{
    return SumXyInX(VectorMultiplyXy(first, second));
}

/* x*x + y*y in lane x */
static inline QW SquaredLengthXy(QW v)
{
    return DotProductXy(v, v);
}

/* row0 * v.x + row1 * v.y + row2 * v.z + row3 in xyz, accumulated in that order; w is v's */
static inline QW TransformPoint(QW v, QW row0, QW row1, QW row2, QW row3)
{
    HostVector4 point = HostVectorFromQuad(v);
    HostVector4 r0 = HostVectorFromQuad(row0), r1 = HostVectorFromQuad(row1), r2 = HostVectorFromQuad(row2), r3 = HostVectorFromQuad(row3);
    float x = point.lane[0], y = point.lane[1], z = point.lane[2];
    int index;
    for (index = 0; index < 3; index++)
    {
        float accumulator = r0.lane[index] * x;
        float product = r1.lane[index] * y;
        accumulator = accumulator + product;
        product = r2.lane[index] * z;
        accumulator = accumulator + product;
        point.lane[index] = accumulator + r3.lane[index];
    }
    return HostQuadFromVector(point);
}

/* the zero vector */
static inline QW VectorZero(void)
{
    return 0;
}

/* a + vf0 + b * s.x in every lane (lane w gains 1 from vf0) */
static inline QW ScaleAddX(QW a, QW b, QW s)
{
    HostVector4 sum = HostVectorFromQuad(a), scaled = HostVectorFromQuad(b);
    float scale = HostVectorFromQuad(s).lane[0];
    int index;
    sum.lane[3] = sum.lane[3] + 1.0f;
    for (index = 0; index < 4; index++)
    {
        float product = scaled.lane[index] * scale;
        sum.lane[index] = sum.lane[index] + product;
    }
    return HostQuadFromVector(sum);
}

static inline QW ScaleAddXScaleFirst(QW a, QW b, QW s)
{
    return ScaleAddX(a, b, s);
}

/* a + vf0 + b * sb.x + c * sc.x in every lane (lane w gains 1 from vf0) */
static inline QW ScaleAddTwoX(QW a, QW b, QW sb, QW c, QW sc)
{
    HostVector4 sum = HostVectorFromQuad(a), first = HostVectorFromQuad(b), second = HostVectorFromQuad(c);
    float firstScale = HostVectorFromQuad(sb).lane[0], secondScale = HostVectorFromQuad(sc).lane[0];
    int index;
    sum.lane[3] = sum.lane[3] + 1.0f;
    for (index = 0; index < 4; index++)
    {
        float product = first.lane[index] * firstScale;
        sum.lane[index] = sum.lane[index] + product;
        product = second.lane[index] * secondScale;
        sum.lane[index] = sum.lane[index] + product;
    }
    return HostQuadFromVector(sum);
}

/* a float's bits in lane x */
static inline QW VectorFromFloat(float value)
{
    u32 bits;
    __builtin_memcpy(&bits, &value, sizeof(bits));
    return HostQuadFromLowWord(bits);
}

typedef struct VectorHolder { QW m_q; } VectorHolder; /* the typedef lets a C source name it too */
static inline VectorHolder VectorHolderFromFloat(float value)
{
    VectorHolder holder;
    holder.m_q = VectorFromFloat(value);
    return holder;
}

static inline VectorHolder VectorHolderFromWord(u32 word)
{
    VectorHolder holder;
    holder.m_q = HostQuadFromLowWord(word);
    return holder;
}

/* (x, y, z) in lanes x to z, lane w the sign of z's word, as the PS2's mfc1 and pcpyld leave it */
static inline VectorHolder VectorHolderFromFloats3(float x, float y, float z)
{
    HostVector4 lanes;
    VectorHolder holder;
    u32 signOfZ;
    lanes.lane[0] = x;
    lanes.lane[1] = y;
    lanes.lane[2] = z;
    __builtin_memcpy(&signOfZ, &z, sizeof(signOfZ));
    signOfZ = (signOfZ & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    __builtin_memcpy(&lanes.lane[3], &signOfZ, sizeof(signOfZ));
    holder.m_q = HostQuadFromVector(lanes);
    return holder;
}

static inline QW VectorOnes(void)
{
    HostVector4 ones;
    int i;
    for (i = 0; i < 4; i++)
        ones.lane[i] = 1.0f;
    return HostQuadFromVector(ones);
}

/* the MAC flags of the PS2: lane x in the top bit of each nibble, sign bits 0xF0, zero bits 0x0F */
static inline int SphereMacFlags(QW first, QW second, QW third, QW ones, QW point, QW radius)
{
    HostVector4 a = HostVectorFromQuad(first), b = HostVectorFromQuad(second), c = HostVectorFromQuad(third);
    HostVector4 w = HostVectorFromQuad(ones), p = HostVectorFromQuad(point), r = HostVectorFromQuad(radius);
    int flags = 0;
    int i;
    for (i = 0; i < 4; i++) {
        float value = a.lane[i] * p.lane[0] + b.lane[i] * p.lane[1] + c.lane[i] * p.lane[2] - w.lane[i] * r.lane[0];
        if (value < 0.0f)
            flags |= 0x80 >> i;
        if (value == 0.0f)
            flags |= 0x8 >> i;
    }
    return flags;
}

/* a 32-bit word in lane x */
static inline QW VectorFromWord(u32 word)
{
    return HostQuadFromLowWord(word);
}

/* per-lane maximum and minimum of x, y and z; w is first's */
static inline QW VectorMaxXyz(QW first, QW second)
{
    HostVector4 a = HostVectorFromQuad(first), b = HostVectorFromQuad(second);
    int index;
    for (index = 0; index < 3; index++)
        a.lane[index] = a.lane[index] > b.lane[index] ? a.lane[index] : b.lane[index];
    return HostQuadFromVector(a);
}

static inline QW VectorMiniXyz(QW first, QW second)
{
    HostVector4 a = HostVectorFromQuad(first), b = HostVectorFromQuad(second);
    int index;
    for (index = 0; index < 3; index++)
        a.lane[index] = a.lane[index] < b.lane[index] ? a.lane[index] : b.lane[index];
    return HostQuadFromVector(a);
}

/* row0.xyz . v.xyz, row1.xyz . v.xyz, row2.xyz . v.xyz in lanes x, y, z, summed in retail's orders ((x + y) + z, (y + x) + z, (z + x) + y);
   w is row0's */
static inline QW RowDots(QW row0, QW row1, QW row2, QW v)
{
    HostVector4 result = HostVectorFromQuad(row0), r1 = HostVectorFromQuad(row1), r2 = HostVectorFromQuad(row2), point = HostVectorFromQuad(v);
    float product0[3], product1[3], product2[3];
    int index;
    for (index = 0; index < 3; index++)
    {
        product0[index] = result.lane[index] * point.lane[index];
        product1[index] = r1.lane[index] * point.lane[index];
        product2[index] = r2.lane[index] * point.lane[index];
    }
    result.lane[0] = (product0[0] + product0[1]) + product0[2];
    result.lane[1] = (product1[1] + product1[0]) + product1[2];
    result.lane[2] = (product2[2] + product2[0]) + product2[1];
    return HostQuadFromVector(result);
}

/* x*x' + y*y' + z*z' in lane x, summed (x + y) + z; lanes y and z hold y*y' and z*z', w is first's */
static inline QW DotProduct(QW first, QW second)
{
    HostVector4 a = HostVectorFromQuad(first), b = HostVectorFromQuad(second);
    float productX = a.lane[0] * b.lane[0], productY = a.lane[1] * b.lane[1], productZ = a.lane[2] * b.lane[2];
    float accumulator = productX + productY;
    a.lane[0] = accumulator + productZ;
    a.lane[1] = productY;
    a.lane[2] = productZ;
    return HostQuadFromVector(a);
}

static inline QW DotProductByReference(const QW &first, const QW &second)
{
    return DotProduct(first, second);
}

/* first x second in xyz (vopmula then vopmsub: each lane a product minus a product, both rounded); w is first's */
static inline QW CrossProduct(QW first, QW second)
{
    HostVector4 a = HostVectorFromQuad(first), b = HostVectorFromQuad(second);
    float accumulatorX = a.lane[1] * b.lane[2], accumulatorY = a.lane[2] * b.lane[0], accumulatorZ = a.lane[0] * b.lane[1];
    float subtrahendX = b.lane[1] * a.lane[2], subtrahendY = b.lane[2] * a.lane[0], subtrahendZ = b.lane[0] * a.lane[1];
    a.lane[0] = accumulatorX - subtrahendX;
    a.lane[1] = accumulatorY - subtrahendY;
    a.lane[2] = accumulatorZ - subtrahendZ;
    return HostQuadFromVector(a);
}

/* row0 * v.x + row1 * v.y + row2 * v.z in xyz, accumulated in that order; w is v's */
static inline QW TransformVector(QW v, QW row0, QW row1, QW row2)
{
    HostVector4 point = HostVectorFromQuad(v);
    HostVector4 r0 = HostVectorFromQuad(row0), r1 = HostVectorFromQuad(row1), r2 = HostVectorFromQuad(row2);
    float x = point.lane[0], y = point.lane[1], z = point.lane[2];
    int index;
    for (index = 0; index < 3; index++)
    {
        float accumulator = r0.lane[index] * x;
        float product = r1.lane[index] * y;
        accumulator = accumulator + product;
        product = r2.lane[index] * z;
        point.lane[index] = accumulator + product;
    }
    return HostQuadFromVector(point);
}

/* the same result as TransformVector: the operand order of the asm form is a register-allocation choice of the PS2 compiler */
static inline QW TransformVectorRowsFirst(QW v, QW row0, QW row1, QW row2)
{
    return TransformVector(v, row0, row1, row2);
}

/* a * scaleA.x + b * scaleB.x in every lane */
static inline QW BlendX(QW scaleA, QW a, QW scaleB, QW b)
{
    HostVector4 first = HostVectorFromQuad(a), second = HostVectorFromQuad(b);
    float firstScale = HostVectorFromQuad(scaleA).lane[0], secondScale = HostVectorFromQuad(scaleB).lane[0];
    int index;
    for (index = 0; index < 4; index++)
    {
        float accumulator = first.lane[index] * firstScale;
        float product = second.lane[index] * secondScale;
        first.lane[index] = accumulator + product;
    }
    return HostQuadFromVector(first);
}

/* lane x as a 32-bit word */
static inline u32 VectorWordX(QW v)
{
    return (u32)(u128)v;
}

/* lane x as a float */
static inline float LaneXMoved(QW v)
{
    float value;
    u32 bits = (u32)(u128)v;
    __builtin_memcpy(&value, &bits, sizeof(value));
    return value;
}

/* lane 0 (x) as a float: on the PS2 held in a general register by qmfc2.ni */
static inline float LaneXInGeneralRegister(QW v)
{
    float value;
    u32 bits = (u32)(u128)v;
    __builtin_memcpy(&value, &bits, sizeof(value));
    return value;
}

/* lane 0 (x) stored as a 32-bit word */
static inline void StoreLaneXWord(void *address, QW v)
{
    *(u32 *)address = (u32)(u128)v;
}

static inline void StoreLaneXWordMoved(void *address, QW v)
{
    StoreLaneXWord(address, v);
}

/* a quadword moved between register files: unchanged */
static inline QW VectorFromQuad(QW quad)
{
    return quad;
}

/* a word loaded into lane x of a holder, the other lanes 0 */
static inline VectorHolder VectorHolderLoadWord(const u32 *word)
{
    VectorHolder holder;
    holder.m_q = HostQuadFromLowWord(*word);
    return holder;
}

static inline VectorHolder LoadWordGeneral(const u32 *word)
{
    return VectorHolderLoadWord(word);
}

#ifdef __cplusplus
/* a float read through its address in lane x of a holder, the other lanes 0 */
static inline VectorHolder VectorHolderFromMemory(const float &value)
{
    return VectorHolderFromFloat(value);
}

static inline QW VectorFromMemory(const float &value)
{
    return VectorFromFloat(value);
}
#endif

static inline VectorHolder VectorHolderFromValue(float value)
{
    return VectorHolderFromFloat(value);
}

/* a quadword moved between register files: unchanged */
static inline QW GeneralFromVector(QW vector)
{
    return vector;
}

/* a float's bits in lane x of a holder, the other lanes 0 */
static inline VectorHolder VectorHolderMoveFloat(float value)
{
    VectorHolder holder;
    holder.m_q = VectorFromFloat(value);
    return holder;
}

static inline QW DotProductSharingOnes(QW first, QW second)
{
    return DotProduct(first, second);
}

/* the dot product of x, y and z as a 32-bit word */
static inline u32 DotProductWord(QW first, QW second)
{
    return VectorWordX(DotProduct(first, second));
}

static inline QW VectorCopy(QW v)
{
    return v;
}

static inline QW InsertLaneXIntoY(QW into, QW from)
{
    HostVector4 result = HostVectorFromQuad(into);
    result.lane[1] = HostVectorFromQuad(from).lane[0];
    return HostQuadFromVector(result);
}

static inline QW InsertLaneXIntoZ(QW into, QW from)
{
    HostVector4 result = HostVectorFromQuad(into);
    result.lane[2] = HostVectorFromQuad(from).lane[0];
    return HostQuadFromVector(result);
}

static inline QW InsertLaneYIntoX(QW into, QW from)
{
    HostVector4 result = HostVectorFromQuad(into);
    result.lane[0] = HostVectorFromQuad(from).lane[1];
    return HostQuadFromVector(result);
}

static inline QW InsertLaneYIntoZ(QW into, QW from)
{
    HostVector4 result = HostVectorFromQuad(into);
    result.lane[2] = HostVectorFromQuad(from).lane[1];
    return HostQuadFromVector(result);
}

static inline QW InsertLaneZIntoX(QW into, QW from)
{
    HostVector4 result = HostVectorFromQuad(into);
    result.lane[0] = HostVectorFromQuad(from).lane[2];
    return HostQuadFromVector(result);
}

static inline QW InsertLaneZIntoY(QW into, QW from)
{
    HostVector4 result = HostVectorFromQuad(into);
    result.lane[1] = HostVectorFromQuad(from).lane[2];
    return HostQuadFromVector(result);
}

static inline QW VectorClearW(QW v)
{
    HostVector4 result = HostVectorFromQuad(v);
    result.lane[3] = 0.0f;
    return HostQuadFromVector(result);
}

static inline QW SumXyzInW(QW v)
{
    HostVector4 result = HostVectorFromQuad(v);
    result.lane[3] = result.lane[0] + result.lane[1] + result.lane[2];
    return HostQuadFromVector(result);
}

static inline QW BlendThreeX(QW sa, QW a, QW sb, QW b, QW sc, QW c)
{
    HostVector4 sum = HostVectorFromQuad(BlendX(sa, a, sb, b)), third = HostVectorFromQuad(c);
    float scale = HostVectorFromQuad(sc).lane[0];
    int index;
    for (index = 0; index < 4; index++)
        sum.lane[index] += third.lane[index] * scale;
    return HostQuadFromVector(sum);
}

static inline QW BlendFourX(QW sa, QW a, QW sb, QW b, QW sc, QW c, QW sd, QW d)
{
    HostVector4 sum = HostVectorFromQuad(BlendThreeX(sa, a, sb, b, sc, c)), fourth = HostVectorFromQuad(d);
    float scale = HostVectorFromQuad(sd).lane[0];
    int index;
    for (index = 0; index < 4; index++)
        sum.lane[index] += fourth.lane[index] * scale;
    return HostQuadFromVector(sum);
}

static inline QW HostBlendThreeLane(int lane, QW sa, QW a, QW sb, QW b, QW sc, QW c)
{
    HostVector4 sum, first = HostVectorFromQuad(a), second = HostVectorFromQuad(b), third = HostVectorFromQuad(c);
    float scaleFirst = HostVectorFromQuad(sa).lane[lane], scaleSecond = HostVectorFromQuad(sb).lane[lane], scaleThird = HostVectorFromQuad(sc).lane[lane];
    int index;
    for (index = 0; index < 4; index++)
        sum.lane[index] = first.lane[index] * scaleFirst + second.lane[index] * scaleSecond + third.lane[index] * scaleThird;
    return HostQuadFromVector(sum);
}

static inline QW BlendThreeY(QW sa, QW a, QW sb, QW b, QW sc, QW c)
{
    return HostBlendThreeLane(1, sa, a, sb, b, sc, c);
}

static inline QW BlendThreeZ(QW sa, QW a, QW sb, QW b, QW sc, QW c)
{
    return HostBlendThreeLane(2, sa, a, sb, b, sc, c);
}

static inline QW TransformVector4(QW v, QW row0, QW row1, QW row2, QW row3)
{
    HostVector4 product, vector = HostVectorFromQuad(v);
    HostVector4 first = HostVectorFromQuad(row0), second = HostVectorFromQuad(row1), third = HostVectorFromQuad(row2), fourth = HostVectorFromQuad(row3);
    int index;
    for (index = 0; index < 4; index++)
        product.lane[index] = first.lane[index] * vector.lane[0] + second.lane[index] * vector.lane[1] + third.lane[index] * vector.lane[2] + fourth.lane[index] * vector.lane[3];
    return HostQuadFromVector(product);
}

#endif /* __mips__ */
#endif
