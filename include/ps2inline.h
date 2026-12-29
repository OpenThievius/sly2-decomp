/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Shared inline-assembly helpers for the instructions GCC cannot emit (ruled 2026-11-11, docs/build/inline-asm-helpers.md): each wraps
   one such instruction (plus the register move it needs), reused across retail's functions, never one function's own code. No
   register pins and no "memory" clobber; only the barriers (`sync`, `ei`, and the empty `SchedulingBarrier`) are volatile, so they do not move. A matched source includes
   this header and writes no asm of its own (scripts/matching/record.py). VU0 macro instructions: include/vu0inline.h. C and C++.

   A quadword held in a 128-bit register (a vector returned or passed by value) is a QW (include/types.h): GCC cannot shift it (no
   TImode shifts) and a union or struct goes through memory, so a lane comes out through these helpers. Measured in the pilot of
   2026-11-11: one instruction per helper lets the scheduler place each as retail does (LaneX after RotateWords3 matched 0x1430C8). */
#ifndef SLY2_PS2INLINE_H
#define SLY2_PS2INLINE_H
#include "types.h"
#ifdef __mips__ /* the PS2 build: the helpers below; a host (no __mips__) gets their plain C forms after the #else */
/* lane 0 (x) of a quadword as a float: mtc1 reads the register's low word */
static inline float LaneX(QW q)
{
    float f;
    asm("mtc1 %1, %0" : "=f"(f) : "r"(q));
    return f;
}

/* lane 2 (z) of a quadword as a float: pextuw puts word 2 low, mtc1 moves it */
static inline float LaneZ(QW q)
{
    float f;
    u32 word;
    asm("pextuw %1, $0, %2\n\tmtc1 %1, %0" : "=f"(f), "=&r"(word) : "r"(q));
    return f;
}

/* word 2 of a quadword in a general register (pextuw with $zero): the caller moves it where it needs it */
static inline u32 LaneWordZ(QW q)
{
    u32 word;
    asm("pextuw %0, $0, %1" : "=&r"(word) : "r"(q));
    return word;
}

/* lane 2 (z) as a float held in a general register: pextuw only. GCC emits the mtc1 itself where the float is needed, so it schedules
   that move by its latency as retail does (FJtLandsWithin, UpdateStreamAmbPositional, SetHbskHbsks); LaneZ keeps the two together */
static inline float LaneZInGeneralRegister(QW q)
{
    float z;
    asm("pextuw %0, $0, %1" : "=r"(z) : "r"(q));
    return z;
}

/* lane 1 (y) as a float held in a general register: prot3w only, the mtc1 left to GCC as for LaneZInGeneralRegister */
static inline float LaneYInGeneralRegister(QW q)
{
    float y;
    asm("prot3w %0, %1" : "=r"(y) : "r"(q));
    return y;
}

/* sqrt.s: the square root of a float. The one Sqrt helper form (docs/contributing/exceptions.md): `volatile` so nothing moves it, and an early-clobber
   output because retail's helper keeps the result out of the operand's register (measured on every sqrt.s user, 16 sources: none gets worse, six get
   closer, two reach 0). Retail's bare `sqrt.s` is not a C operation. Was copied into 14 files under six names (Sqrt, SqrtF, SqrtfAsm, sqrtf, SqrtHazard,
   SqrtSetSlot1B17B8); one definition now, which a port replaces. Computes: sqrtf(x), single precision (no denormals, infinities or NaNs on the PS2 FPU). */
static inline float Sqrt(float x)
{
    float root;
    asm volatile("sqrt.s %0, %1" : "=&f"(root) : "f"(x));
    return root;
}

/* mtc1 from a 32-bit word: the word's bits as a float. Paired with LaneWordZ it lets the scheduler place pextuw and mtc1 apart, as
   retail does when it extracts several lanes before moving them (0x184510, 0x18A350, 0x1E1238, 0x1E12E0, 0x1E57A0, 0x20D1F8, ...) */
static inline float FloatFromWord(u32 word)
{
    float f;
    asm("mtc1 %1, %0" : "=f"(f) : "r"(word));
    return f;
}

/* prot3w: rotate the three low words, word 1 lands in word 0 (LaneX(RotateWords3(q)) is lane y) */
static inline QW RotateWords3(QW q)
{
    QW rotated;
    asm("prot3w %0, %1" : "=r"(rotated) : "r"(q));
    return rotated;
}

/* pextlw: interleave the low words of two registers, `low` in word 0 and `high` in word 1 */
static inline QW InterleaveLowWords(float high, float low)
{
    QW packed;
    asm("pextlw %0, %1, %2" : "=r"(packed) : "r"(high), "r"(low));
    return packed;
}

/* Lane x of a quadword into all four words: two pextlw in one block, as retail's float splat of a value already in a quadword
   (func_00225300). Ruled 2026-12-22 */
static inline QW SplatLowWord(QW word)
{
    QW pair, splat;
    asm("pextlw %0, %2, %2\n\tpextlw %1, %0, %0" : "=r"(pair), "=r"(splat) : "r"(word));
    return splat;
}

/* pcpyld: `high`'s low doubleword above `low`'s low doubleword */
static inline QW JoinLowDoublewords(float high, QW low)
{
    QW joined;
    asm("pcpyld %0, %1, %2" : "=r"(joined) : "r"(high), "r"(low));
    return joined;
}

/* pcpyud: the upper doublewords of two quadwords, `first` in the low half (6 retail functions, 0x1664A0 and 0x1E9858 among them) */
static inline QW JoinHighDoublewords(QW first, QW second)
{
    QW joined;
    asm("pcpyud %0, %1, %2" : "=r"(joined) : "r"(first), "r"(second));
    return joined;
}

/* The two MMI blocks of a 3x3 transpose (TransformGeom; the same sequences are in PostCrvSoLoad; ruled 2026-12-22). First pextlw/pextuw of
   rows x, y and of row z with zero */
static inline void InterleaveRows3(QW rowX, QW rowY, QW rowZ, QW *lowXy, QW *highXy, QW *lowZ, QW *highZ)
{
    QW interleavedLowXy, interleavedHighXy, interleavedLowZ, interleavedHighZ;
    asm("pextlw %0, %5, %4\n\tpextuw %1, %5, %4\n\tpextlw %2, $0, %6\n\tpextuw %3, $0, %6"
        : "=&r"(interleavedLowXy), "=&r"(interleavedHighXy), "=&r"(interleavedLowZ), "=&r"(interleavedHighZ)
        : "r"(rowX), "r"(rowY), "r"(rowZ));
    *lowXy = interleavedLowXy;
    *highXy = interleavedHighXy;
    *lowZ = interleavedLowZ;
    *highZ = interleavedHighZ;
}

/* then pcpyld/pcpyud/pcpyld: the three columns */
static inline void JoinColumns3(QW lowXy, QW highXy, QW lowZ, QW highZ, QW *columnX, QW *columnY, QW *columnZ)
{
    QW joinedX, joinedY, joinedZ;
    asm("pcpyld %0, %5, %3\n\tpcpyud %1, %3, %5\n\tpcpyld %2, %6, %4"
        : "=&r"(joinedX), "=&r"(joinedY), "=&r"(joinedZ)
        : "r"(lowXy), "r"(highXy), "r"(lowZ), "r"(highZ));
    *columnX = joinedX;
    *columnY = joinedY;
    *columnZ = joinedZ;
}

/* Lanes x, y, z of a quadword from three floats: mfc1 x3, pextlw, pcpyld in one block. Retail always writes the pextlw and pcpyld result into the
   register of the low operand and keeps the five instructions adjacent (about 40 functions); split across two helpers the scheduler puts an
   epilogue load between them. Ruling (Theo, 2026-11-15): one helper, like SquaredLengthXy (docs/build/inline-asm-helpers.md). The second register
   is a quadword too, as pextlw and pcpyld read it whole (ruled 2026-12-23) */
static inline QW VectorFromFloats3(float x, float y, float z)
{
    QW packed;
    QW second;
    asm("mfc1 %0, %2\n\tmfc1 %1, %3\n\tpextlw %0, %1, %0\n\tmfc1 %1, %4\n\tpcpyld %0, %1, %0" : "=&r"(packed), "=&r"(second) : "f"(x), "f"(y), "f"(z));
    return packed;
}

/* Lanes x, y, z, w of a quadword from four floats: VectorFromFloats3 with the fourth lane, in one block for the same reason. The full
   sequence occurs in one function (LoadOptionFromBrx, 0x13E818). Ruling (Theo, 2026-12-24): one helper (docs/contributing/exceptions.md) */
static inline QW VectorFromFloats4(float x, float y, float z, float w)
{
    QW packed;
    QW second;
    u32 word;
    asm("mfc1 %0, %3\n\tmfc1 %1, %4\n\tpextlw %0, %1, %0\n\tmfc1 %1, %5\n\tmfc1 %2, %6\n\tpextlw %1, %2, %1\n\tpcpyld %0, %1, %0"
        : "=&r"(packed), "=&r"(second), "=&r"(word) : "f"(x), "f"(y), "f"(z), "f"(w));
    return packed;
}

/* pand: the 128-bit AND of two quadwords in general registers (a plain C `&` on QW fails: "unsupported wide integer operation"). Retail ANDs two
   axis bitsets of sixteen bytes each in one instruction (CobstacleFindPathzoneBox); the same instruction appears in three SDK-range functions that
   stay assembly (0x233470, 0x233638, 0x2401D8) */
static inline QW QuadAnd(QW first, QW second)
{
    QW both;
    asm("pand %0, %1, %2" : "=r"(both) : "r"(first), "r"(second));
    return both;
}

/* mfc1 into a quadword: a float in the low word of a general register, from where GCC moves it to a VU0 register (qmtc2) or stores it
   (FRenderRipPosMat; the scale of PresetJtAccelPipe and UpdateMurrayCarry) */
static inline QW QuadFromFloat(float value)
{
    QW quad;
    asm("mfc1 %0, %1" : "=r"(quad) : "f"(value));
    return quad;
}

/* sync: a memory barrier, volatile so that it stays where it is */
static inline void MemoryBarrier(void)
{
    asm volatile("sync");
}

/* ei: enable interrupts, volatile like sync so that it stays where it is. An interrupt handler ends with MemoryBarrier(); EnableInterrupts();
   (sly1-decomp's SyncAndEnableInterrupts: ResetGs, VBlankS_Interrupt) */
static inline void EnableInterrupts(void)
{
    asm volatile("ei");
}

/* Scheduling helpers (ruled 2026-11-30, a pilot: docs/toolchain/fence-search.md; AGENTS.md). They emit no instruction. They exist because
   retail's allocator or scheduler took a choice that no plain wording of the C reproduces, and a source may use them only as the last
   resort, after the wording search, with `// fence-ok: <what it fixes>` on the same line (scripts/matching/check_source.py), and at most
   the two sources that have them (pilot closed 2026-11-30; tests/check_repository.py). A host's ps2inline.h defines both empty.

   SchedulingBarrier: sched1 and sched2 move nothing across it and reorg does not fill a delay slot across it. Computes: nothing. */
static inline void SchedulingBarrier(void)
{
    asm volatile("");
}

/* REGISTER_FENCE(x) / REGISTER_FENCE_FLOAT(x): x keeps its own pseudo (combine cannot fold its value into a later instruction) and its
   life gains a set and a use, which moves its priority in the allocator. Computes: nothing, x is unchanged. Not volatile. */
#define REGISTER_FENCE(variable) asm("" : "+r"(variable))
#define REGISTER_FENCE_FLOAT(variable) asm("" : "+f"(variable))

/* mfc0 Status: the COP0 status register, read into a general register. The libkernel wrappers around a syscall test its EIE bit (0x10000) to
   disable interrupts only when they are on, and restore them after (DisableIntcSafe, EnableIntc, DisableDmac, func_00235248). Volatile: the
   register is changed by the hardware and by ei and di, and retail reads it where the source did, straight into the variable it masks in
   place (measured 2026-11-30: 16 without volatile, 0 with it, on all four). */
static inline u32 ReadStatusRegister(void)
{
    u32 value;
    asm volatile("mfc0 %0, $12" : "=r"(value));
    return value;
}

/* mfc0 Count: the COP0 count register (register 9), read into a general register. TickReadCount and StaticInitClock read it to
   timestamp the game clock. Volatile: the hardware advances it every cycle, so each read must stay where the source put it
   (same form as ReadStatusRegister). Computes: the cycle count in the whole 64-bit register, as mfc0 leaves it (the low 32 bits sign
   extended): a caller masks it itself, which is the and retail's code does. */
static inline u64 ReadCountRegister(void)
{
    u64 value;
    asm volatile("mfc0 %0, $9" : "=r"(value));
    return value;
}

/* The saved register context of a new thread, for func_002355E0 only (ruled 2026-12-25).
   sq of $zero: sixteen zero bytes (GCC's movti stores zero only through a register). One instruction. */
static inline void StoreZeroQuadword(void *base, const int offset)
{
    asm volatile("sq $0, %1(%0)" : : "r"(base), "i"(offset));
}
/* a saved 32-bit register widened in place to the kernel's 128-bit slot. Three instructions, scratch $t0 */
static inline void WidenSavedWord(void *base, const int offset)
{
    asm volatile("lw $8, %1(%0)\n\tsd $8, %1(%0)\n\tsd $0, %2(%0)" : : "r"(base), "i"(offset), "i"(offset + 8) : "$8");
}
/* a word stored sign-extended into a slot. Two instructions, scratch $t0 */
static inline void StoreWidenedWord(void *base, const int offset, int value)
{
    asm volatile("sll $8, %2, 0\n\tsd $8, %1(%0)" : : "r"(base), "i"(offset), "r"(value) : "$8");
}

/* The TLB's Wired register, then the barrier that makes it take effect (ruled 2026-12-25 for InitTLB32MB, its one user;
   source:sly1-decomp SetTlbWired) */
static inline void WriteWiredRegister(u32 value)
{
    asm volatile("mtc0 %z0, $6\n\tsync.p" : : "rJ"(value));
}

/* $gp, the global pointer register. Retail never addresses data through it (-G0); Sony's libraries use it as an ordinary register to
   switch a callback's global pointer: ChangeGP saves $gp, loads the callback's own value, calls it, and restores $gp. Volatile, so that
   the saves, loads and restores stay in program order around the call; the registers are not allocated by the compiler (fixed).
   Measured 2026-11-30: SwapGlobalPointer gives HandleCdPoweroff score 0 (a register pin scored 4, a separate read helper 2). */
static inline u32 SwapGlobalPointer(const u32 *source)
{
    u32 saved;
    asm volatile("move %0, $28\n\tlw $28, %1" : "=r"(saved) : "m"(*source));
    return saved;
}

/* Load $gp without saving it: an interrupt handler that calls a callback with the callback's own gp and never restores it
   (HandleTimerInterrupt, the timer compare handler: retail has the lw and no move). */
static inline void LoadGlobalPointer(const u32 *source)
{
    asm volatile("lw $28, %0" : : "m"(*source));
}

/* The same swap when the new value is already in a register (a table entry's gp loaded with the callback). */
static inline u32 SwapGlobalPointerFromRegister(u32 value)
{
    u32 saved;
    asm volatile("move %0, $28\n\tmove $28, %1" : "=&r"(saved) : "r"(value));
    return saved;
}

static inline u32 ReadGlobalPointer(void)
{
    u32 value;
    asm volatile("move %0, $28" : "=r"(value));
    return value;
}

static inline void WriteGlobalPointer(u32 value)
{
    asm volatile("move $28, %0" : : "r"(value));
}

/* The same five with a "memory" clobber, for the callers where retail reloads a table pointer, callback, index or flags after the $gp
   switch and before the call (the switch is a barrier to the compiler's loads, as ChangeGP's own macro was in retail). Measured 2026-11-30:
   HandleSifRpcEnd 8 -> 0 and DispatchMpegCallback 18 -> 0 with them, func_0023A420 9 -> 6; the plain helpers above stay for the functions that
   match without the reload (HandleCdPoweroff drops from 0 to 6 with a clobber). "memory" is allowed on $28 asms only (tests/check_repository.py). */
static inline u32 SwapGlobalPointerClobber(const u32 *source)
{
    u32 saved;
    asm volatile("move %0, $28\n\tlw $28, %1" : "=r"(saved) : "m"(*source) : "memory");
    return saved;
}

static inline u32 SwapGlobalPointerFromRegisterClobber(u32 value)
{
    u32 saved;
    asm volatile("move %0, $28\n\tmove $28, %1" : "=&r"(saved) : "r"(value) : "memory");
    return saved;
}

static inline void LoadGlobalPointerClobber(const u32 *source)
{
    asm volatile("lw $28, %0" : : "m"(*source) : "memory");
}

/* sw of $gp straight to memory: an alarm slot remembers its owner's $gp (func_0023A420). Ruled 2026-12-23 */
static inline void StoreGlobalPointerClobber(u32 *destination)
{
    asm volatile("sw $28, %0" : "=m"(*destination) : : "memory");
}

static inline u32 ReadGlobalPointerClobber(void)
{
    u32 value;
    asm volatile("move %0, $28" : "=r"(value) : : "memory");
    return value;
}

static inline void WriteGlobalPointerClobber(u32 value)
{
    asm volatile("move $28, %0" : : "r"(value) : "memory");
}

/* cfc2.ni of $vi29, the VPU status register, which the VU and VIF1 units change: volatile, so each poll reads it (sceGsSyncPath). Ruled 2026-12-23 */
static inline u32 ReadVpuStatusRegister(void)
{
    u32 value;
    asm volatile("cfc2.ni %0, $vi29" : "=r"(value));
    return value;
}

/* multu: unsigned 32 x 32 to 64 bits, high word and low word out of HI and LO (the "h" and "l" constraints name those registers, so GCC
   schedules the mfhi and mflo itself). libgcc's umul_ppmm: __divdi3, __moddi3, __udivdi3 and __umoddi3 each give retail's multu, mfhi, mflo
   with the same registers through it (2026-11-15) */
static inline void MultiplyUnsignedWide(u32 left, u32 right, u32 *high, u32 *low)
{
    u32 highWord, lowWord;
    asm("multu %2,%3" : "=l"(lowWord), "=h"(highWord) : "d"(left), "d"(right));
    *high = highWord;
    *low = lowWord;
}

#else /* !__mips__ */
/* Host forms (a port's build: 64-bit, no __mips__). Plain C with the same names and the same results, never compiled into the PS2 image.
   A QW is a 128-bit integer whose word i is bits 32*i to 32*i+31 (lane x is word 0, w is word 3), as in an EE register, so the lanes are read
   with shifts and the result does not depend on the host's byte order. A float that the PS2 code holds in a general register is there
   sign-extended to 64 bits (mfc1 and lw do it); the MMI forms below keep that, so the words they copy from it are retail's. Bits the PS2 leaves
   as whatever the register held (the upper 64 bits after mfc1 or lw) are 0 here. Float arithmetic is the host's IEEE single precision:
   the PS2 FPU has no denormals, infinities or NaNs and rounds toward zero, so the lowest bit can differ. */

static inline u32 HostWordOfQuad(QW quad, int index)
{
    return (u32)((u128)quad >> (32 * index));
}

static inline QW HostQuadFromWords(u32 word0, u32 word1, u32 word2, u32 word3)
{
    return (QW)((u128)word0 | ((u128)word1 << 32) | ((u128)word2 << 64) | ((u128)word3 << 96));
}

static inline float HostFloatFromBits(u32 bits)
{
    float value;
    __builtin_memcpy(&value, &bits, sizeof(value));
    return value;
}

static inline u32 HostBitsFromFloat(float value)
{
    u32 bits;
    __builtin_memcpy(&bits, &value, sizeof(bits));
    return bits;
}

/* the upper word of a 32-bit value sign-extended to 64 bits, as mfc1 and lw leave it in an EE general register */
static inline u32 HostSignWord(u32 word)
{
    return (word & 0x80000000u) ? 0xFFFFFFFFu : 0u;
}

/* lane x as a float */
static inline float LaneX(QW q)
{
    return HostFloatFromBits(HostWordOfQuad(q, 0));
}

/* lane z as a float */
static inline float LaneZ(QW q)
{
    return HostFloatFromBits(HostWordOfQuad(q, 2));
}

/* word 2 (lane z) as a 32-bit word */
static inline u32 LaneWordZ(QW q)
{
    return HostWordOfQuad(q, 2);
}

/* lane z as a float (on the PS2 held in a general register first) */
static inline float LaneZInGeneralRegister(QW q)
{
    return HostFloatFromBits(HostWordOfQuad(q, 2));
}

/* lane y as a float (prot3w puts word 1 low) */
static inline float LaneYInGeneralRegister(QW q)
{
    return HostFloatFromBits(HostWordOfQuad(q, 1));
}

/* the square root of a float. The PS2 FPU's sqrt.s of a negative number gives the root of its magnitude (and sets a flag), so the host takes
   the root of |x| too, never a NaN */
static inline float Sqrt(float x)
{
    return __builtin_sqrtf(__builtin_fabsf(x));
}

/* a 32-bit word's bits as a float */
static inline float FloatFromWord(u32 word)
{
    return HostFloatFromBits(word);
}

/* prot3w: words (1, 2, 0, 3) of q in words 0 to 3 */
static inline QW RotateWords3(QW q)
{
    return HostQuadFromWords(HostWordOfQuad(q, 1), HostWordOfQuad(q, 2), HostWordOfQuad(q, 0), HostWordOfQuad(q, 3));
}

/* pextlw of two floats held in general registers: low, high, then their sign-extension words */
static inline QW InterleaveLowWords(float high, float low)
{
    u32 highBits = HostBitsFromFloat(high);
    u32 lowBits = HostBitsFromFloat(low);
    return HostQuadFromWords(lowBits, highBits, HostSignWord(lowBits), HostSignWord(highBits));
}

/* SplatLowWord: word 0 in all four words */
static inline QW SplatLowWord(QW word)
{
    u32 low = HostWordOfQuad(word, 0);
    return HostQuadFromWords(low, low, low, low);
}

/* pcpyld: low's low doubleword, then high's (the float and its sign-extension word) */
static inline QW JoinLowDoublewords(float high, QW low)
{
    u32 highBits = HostBitsFromFloat(high);
    return HostQuadFromWords(HostWordOfQuad(low, 0), HostWordOfQuad(low, 1), highBits, HostSignWord(highBits));
}

static inline void InterleaveRows3(QW rowX, QW rowY, QW rowZ, QW *lowXy, QW *highXy, QW *lowZ, QW *highZ)
{
    *lowXy = HostQuadFromWords(HostWordOfQuad(rowX, 0), HostWordOfQuad(rowY, 0), HostWordOfQuad(rowX, 1), HostWordOfQuad(rowY, 1));
    *highXy = HostQuadFromWords(HostWordOfQuad(rowX, 2), HostWordOfQuad(rowY, 2), HostWordOfQuad(rowX, 3), HostWordOfQuad(rowY, 3));
    *lowZ = HostQuadFromWords(HostWordOfQuad(rowZ, 0), 0, HostWordOfQuad(rowZ, 1), 0);
    *highZ = HostQuadFromWords(HostWordOfQuad(rowZ, 2), 0, HostWordOfQuad(rowZ, 3), 0);
}

static inline void JoinColumns3(QW lowXy, QW highXy, QW lowZ, QW highZ, QW *columnX, QW *columnY, QW *columnZ)
{
    *columnX = HostQuadFromWords(HostWordOfQuad(lowXy, 0), HostWordOfQuad(lowXy, 1), HostWordOfQuad(lowZ, 0), HostWordOfQuad(lowZ, 1));
    *columnY = HostQuadFromWords(HostWordOfQuad(lowXy, 2), HostWordOfQuad(lowXy, 3), HostWordOfQuad(lowZ, 2), HostWordOfQuad(lowZ, 3));
    *columnZ = HostQuadFromWords(HostWordOfQuad(highXy, 0), HostWordOfQuad(highXy, 1), HostWordOfQuad(highZ, 0), HostWordOfQuad(highZ, 1));
}

/* lanes x, y, z from three floats; word 3 is z's sign-extension word, as retail's mfc1 and pcpyld leave it (0 for z >= 0, all ones
   otherwise: a NaN pattern, so the lane is not a number to read) */
static inline QW JoinHighDoublewords(QW first, QW second)
{
    return HostQuadFromWords(HostWordOfQuad(first, 2), HostWordOfQuad(first, 3), HostWordOfQuad(second, 2), HostWordOfQuad(second, 3));
}

static inline QW VectorFromFloats3(float x, float y, float z)
{
    u32 zBits = HostBitsFromFloat(z);
    return HostQuadFromWords(HostBitsFromFloat(x), HostBitsFromFloat(y), zBits, HostSignWord(zBits));
}

static inline QW VectorFromFloats4(float x, float y, float z, float w)
{
    return HostQuadFromWords(HostBitsFromFloat(x), HostBitsFromFloat(y), HostBitsFromFloat(z), HostBitsFromFloat(w));
}

/* pand: the 128-bit AND */
static inline QW QuadAnd(QW first, QW second)
{
    return first & second;
}

/* mfc1 into a quadword: the float in word 0, its sign-extension in word 1, the upper 64 bits 0 (on the PS2 what the register held) */
static inline QW QuadFromFloat(float value)
{
    u32 bits = HostBitsFromFloat(value);
    return HostQuadFromWords(bits, HostSignWord(bits), 0, 0);
}

/* sync: a full memory fence on the host (the PS2 code uses it before reading what DMA or an interrupt handler wrote) */
static inline void MemoryBarrier(void)
{
    __sync_synchronize();
}

/* ei: no interrupts to enable on a host; a port's platform layer replaces the handlers that call it. Does nothing */
static inline void EnableInterrupts(void)
{
}

/* the scheduling helpers emit nothing on the PS2 either: nothing to do, and x is unchanged */
static inline void SchedulingBarrier(void)
{
}

#define REGISTER_FENCE(variable) ((void)(variable))
#define REGISTER_FENCE_FLOAT(variable) ((void)(variable))

/* mfc0 Status: a host has no COP0. Returns 0: interrupts read as off (EIE clear), so the libkernel wrappers neither disable nor re-enable them */
static inline u32 ReadStatusRegister(void)
{
    return 0;
}

/* mfc0 Count: a host has no COP0 cycle counter. Returns 0, so TickReadCount never wraps and MarkClockTick sees no elapsed ticks (it clamps the
   frame to its 1/60 s floor); a port that wants real time supplies its own reader. */
static inline u64 ReadCountRegister(void)
{
    return 0;
}

/* $gp: a host has no global pointer register and its callbacks reach their globals directly, so the switch does nothing. The saved value
   read back is 0, and writing it back does nothing either */
static inline u32 SwapGlobalPointer(const u32 *source)
{
    (void)source;
    return 0;
}

static inline void LoadGlobalPointer(const u32 *source)
{
    (void)source;
}

static inline u32 SwapGlobalPointerFromRegister(u32 value)
{
    (void)value;
    return 0;
}

static inline u32 ReadGlobalPointer(void)
{
    return 0;
}

static inline void WriteGlobalPointer(u32 value)
{
    (void)value;
}

static inline u32 SwapGlobalPointerClobber(const u32 *source)
{
    (void)source;
    return 0;
}

static inline u32 SwapGlobalPointerFromRegisterClobber(u32 value)
{
    (void)value;
    return 0;
}

static inline void LoadGlobalPointerClobber(const u32 *source)
{
    (void)source;
}

static inline void StoreGlobalPointerClobber(u32 *destination)
{
    *destination = 0;
}

static inline u32 ReadGlobalPointerClobber(void)
{
    return 0;
}

static inline void WriteGlobalPointerClobber(u32 value)
{
    (void)value;
}

static inline u32 ReadVpuStatusRegister(void)
{
    return 0;
}

/* multu: the 64-bit product of two unsigned words, split in its high and low words */
static inline void MultiplyUnsignedWide(u32 left, u32 right, u32 *high, u32 *low)
{
    unsigned long long product = (unsigned long long)left * right; /* not u64: long is 32 bits on some hosts */
    *high = (u32)(product >> 32);
    *low = (u32)product;
}

#endif /* __mips__ */
#endif
