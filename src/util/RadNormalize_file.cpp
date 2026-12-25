// SPDX-License-Identifier: GPL-3.0-or-later
// Retail 0X11CF60-0X11E198: one source file, its end from the constructor list (config/us/whole_files.tsv).
// Scalar math: angles, smoothing toward a target, random numbers, quadratics, ranges and colors.
#include "splicesizes.h"
#include "types.h"
#include "sly2.h"
#include "m2c_macros.h"
#include "include_asm.h"
#include "ps2inline.h"

#define PI 3.1415927f
#define TWO_PI 6.2831855f
#define HALF_PI 1.5707964f
#define ONE_OVER_PI 0.31830987f
#define BYTE_TO_UNIT 0.003921569f // 1 / 255
#define UNIT_TO_BYTE 255.0f

extern "C" f32 GModPositive__Fff_11CF60(f32, f32);

// Brings an angle into -pi to pi.
extern "C" f32 RadNormalize__Ff(f32 angle) {
    if ((angle < -PI) || (angle > PI)) {
        angle = GModPositive__Fff_11CF60(angle + PI, TWO_PI) - PI;
    }
    return angle;
}

// Limits a value to -limit to limit.
float GLimitAbs(float value, float limit)
{
    float result = value;
    if (limit < result) {
        result = limit;
    } else {
        limit = -limit;
        if (result < limit)
            result = limit;
    }
    return result;
}

// How a value approaches its target: at the cruise speed, falling to the end speed over the last rampTime.
struct SMP11D018 {
    float cruiseSpeed;
    float endSpeed;
    float rampTime;
};

extern "C" int CSolveQuadratic(float, float, float, float *);

// Moves value toward target for a time step; gives the new value and, when asked, the speed.
extern "C" float GSmooth__FfffP3SMPPf(float value, float target, float dt, SMP11D018 *smooth, float *newVelocity)
{
    float roots[2];
    float position; // the distance left to the target, then the new value
    float velocity;
    int flipped = 0;
    float distance;

    if (smooth->cruiseSpeed == 0.0f) {
        if (newVelocity)
            *newVelocity = 0.0f;
        return value;
    }
    distance = value - target;
    if (distance < 0.0f) {
        distance = -distance;
        flipped = 1;
    }
    float rampDistance = (smooth->endSpeed + smooth->cruiseSpeed) * smooth->rampTime * 0.5f;
    if (rampDistance <= distance) {
        float cruiseTime = (distance - rampDistance) / smooth->cruiseSpeed;
        if (dt <= cruiseTime) {
            velocity = -smooth->cruiseSpeed;
            position = distance - smooth->cruiseSpeed * dt;
        } else {
            dt -= cruiseTime;
            distance = rampDistance;
            goto onRamp;
        }
    } else {
    onRamp:
        int rootCount = CSolveQuadratic((smooth->cruiseSpeed - smooth->endSpeed) / (2.0f * smooth->rampTime), smooth->endSpeed, -distance, roots);
        float timeLeft = roots[rootCount - 1] - dt;
        position = 0.0f;
        if (timeLeft > 0.0f) {
            float speedChange = (smooth->cruiseSpeed - smooth->endSpeed) * timeLeft;
            position = (speedChange * timeLeft) / (2.0f * smooth->rampTime) + smooth->endSpeed * timeLeft;
            velocity = -(smooth->endSpeed + speedChange / smooth->rampTime);
        } else {
            velocity = -smooth->endSpeed;
        }
    }
    if (flipped) {
        position = target - position;
        if (newVelocity)
            *newVelocity = -velocity;
    } else {
        position = position + target;
        if (newVelocity)
            *newVelocity = velocity;
    }
    return position;
}

struct SMP { float cruiseSpeed, endSpeed, rampTime, unknown_0xC; };

// SMP with a limit on how fast the speed itself may change, off at 0.
struct SMPA { float cruiseSpeed, endSpeed, rampTime, maxAcceleration; };

extern "C" float GSmooth__FfffP3SMPPf_11D1C0(float value, float target, float dt, SMP *smooth, float *speedOut);

extern "C" float GSmoothA__FffffP4SMPAPf(float value, float speed, float target, float dt, SMPA *smooth, float *speedOut)
{
    float newSpeed;
    float result = GSmooth__FfffP3SMPPf_11D1C0(value, target, dt, (SMP *)smooth, &newSpeed);
    float maxAcceleration = smooth->maxAcceleration;
    if (0.0f < maxAcceleration) {
        float maxSpeed = speed + maxAcceleration * dt;
        float minSpeed = speed - maxAcceleration * dt;
        if (maxSpeed < newSpeed) {
            float halfStep = dt * 0.5f;
            result = value + speed * dt + maxAcceleration * halfStep * dt;
            newSpeed = maxSpeed;
        } else if (newSpeed < minSpeed) {
            float halfStep = dt * 0.5f;
            result = (value + speed * dt) - maxAcceleration * halfStep * dt;
            newSpeed = minSpeed;
        }
    }
    if (speedOut != 0)
        *speedOut = newSpeed;
    return result;
}

INCLUDE_ASM(0X11D2C8);

struct SMP;

extern "C" float GSmooth__FfffP3SMPPf_11D2D0(float, float, float, SMP *, float *);

extern "C" float RadNormalize__Ff_11D2D0(float);

// GSmooth for angles, the short way round.
extern "C" float RadSmooth__FfffP3SMPPf(float current, float target, float dt, SMP *smooth, float *speedOut) {
    return RadNormalize__Ff_11D2D0(current + GSmooth__FfffP3SMPPf_11D2D0(0.0f, RadNormalize__Ff_11D2D0(target - current), dt, smooth, speedOut));
}

struct SMPA_11D340;

extern "C" f32 GSmoothA__FffffP4SMPAPf_11D340(f32, f32, f32, f32, SMPA_11D340 *, f32 *);

extern "C" f32 RadNormalize__Ff_11D340(f32);

// GSmoothA for angles; retail drops the new angle.
extern "C" void RadSmoothA__FffffP4SMPAPf(f32 current, f32 speed, f32 target, f32 dt, SMPA_11D340 *smooth, f32 *speedOut) {
    RadNormalize__Ff_11D340(current + GSmoothA__FffffP4SMPAPf_11D340(0.0f, speed, RadNormalize__Ff_11D340(target - current), dt, smooth, speedOut));
}

extern "C" {
s32 rand();

#define RANDOM_RAW_LIMIT 905010707
#define RANDOM_FRACTION_STEPS 92699
#define RANDOM_FRACTION_SCALE 1.078760306e-05f // 1 / RANDOM_FRACTION_STEPS

s32 NRandRaw(void) {
    return rand() % RANDOM_RAW_LIMIT;
}
}

extern "C" s32 NRandRaw_11D3F8();

extern "C" s32 NRandInRange(s32 low, s32 high) {
    s32 raw = NRandRaw_11D3F8();
    s32 below = low - 1;
    return low + (raw % (high - below));
}

extern "C" {
s32 NRandRaw_11D448();

float GRandInRange(float low, float high) {
    s32 raw;
    float fraction;
    if (low == high) {
        return low;
    }
    raw = NRandRaw_11D448();
    fraction = (float)(raw % RANDOM_FRACTION_STEPS);
    return low + (high - low) * fraction * RANDOM_FRACTION_SCALE;
}
}

#ifdef __mips__
static inline float GMax(float a, float b) { return a >? b; }
#else
static inline float GMax(float a, float b) { return a > b ? a : b; } /* host: GCC 2.95 has no >? on clang */
#endif

// Whether two values differ by less than the tolerance, relative to the first one when it is above 1.
int FFloatsNear(float a, float b, float tolerance)
{
    return __builtin_fabsf(a - b) / GMax(1.0f, __builtin_fabsf(a)) < tolerance;
}

/* Solves a*x^2 + b*x + c = 0. Returns 0 when the discriminant is negative, 1 (a double root in roots[0]) when the half spread
   sqrt(discriminant)/2a is below 0.0001, else 2 with roots[0] <= roots[1]. a, b and the discriminant are reused in place. */
int CSolveQuadratic(float a, float b, float c, float *roots)
{
    float discriminant = b * b - 4.0f * a * c;
    if (discriminant < 0.0f)
        return 0;
    a = a + a;
    discriminant = Sqrt(discriminant) / a;
    b = b / a;
    if (__builtin_fabsf(discriminant) < 0.0001f) {
        roots[0] = -b;
        return 1;
    }
    float high = -b + discriminant;
    float low = -b - discriminant;
    roots[1] = low;
    roots[0] = high;
    if (low < high) {
        roots[0] = low;
        roots[1] = high;
    }
    return 2;
}

extern "C" {
// A quadratic: constant + linear * t + square * t * t.
typedef struct CLQ {
    f32 constant;
    f32 linear;
    f32 square;
} CLQ;

// The quadratic source(scale * t + offset).
void PrescaleClq__FP3CLQffT0(CLQ *source, CLQ *dest, f32 scale, f32 offset) {
    dest->square = (f32) (source->square * scale * scale);
    dest->linear = (f32) ((2.0f * source->square * scale * offset) + (source->linear * scale));
    dest->constant = (f32) ((source->square * offset * offset) + (source->linear * offset) + source->constant);
}
}

// The sine and cosine of an angle, brought within a quarter turn first.
extern "C" void CalculateSinCos__FfPfT1(float angle, float *sineOut, float *cosineOut)
{
    float halfTurns = (angle + HALF_PI) * ONE_OVER_PI;
    int halfTurnCount = (int)halfTurns;
    if (halfTurns < 0.0f)
        halfTurnCount = halfTurnCount - 1;
    angle = angle - (float)halfTurnCount * PI;
    int odd = halfTurnCount & 1;
    if (odd)
        angle = -angle;
    // The sine as a polynomial: angle holds the next odd power from here on.
    float angleSquared = angle * angle;
    float sine = angle;
    angle = angle * angleSquared;
    sine = sine + angle * -0.16666657f;
    angle = angle * angleSquared;
    sine = sine + angle * 0.0083330255f;
    angle = angle * angleSquared;
    sine = sine + angle * -0.00019807414f;
    angle = angle * angleSquared;
    sine = sine + angle * 2.601887e-06f;
    float lowest = -1.0f;
    float highest = 1.0f;
    if (sine < lowest)
        sine = lowest;
    else if (highest < sine)
        sine = highest;
    float cosineSquared = 1.0f - sine * sine;
    float cosine;
    // cos = sqrt(1 - sin^2) through the Sqrt helper: retail computes the cosine from the clamped sine, not with a second polynomial.
    cosine = Sqrt(cosineSquared);
    if (odd)
        cosine = -cosine;
    *cosineOut = cosine;
    *sineOut = sine;
}

#define DOUBLE_MANTISSA_BITS 52
#define DOUBLE_MANTISSA_MASK 0xFFFFFFFFFFFFFUL
#define DOUBLE_EXPONENT_BIAS 0x3FF
#define FLOAT_MANTISSA_BITS 23
#define FLOAT_MANTISSA_MASK 0x7FFFFFu
#define FLOAT_EXPONENT_BIAS 0x7F

// Drops the fraction of a value by clearing its bits; a fraction of all 1 bits rounds up instead.
double GTrunc(double value)
{
    union { double d; u64 u; } bits;
    bits.d = value;
    u64 raw = bits.u;
    int exponent = (int)((unsigned short)(raw >> DOUBLE_MANTISSA_BITS) & 0x7FF) - DOUBLE_EXPONENT_BIAS;
    if (exponent < 0)
        return 0.0;
    if (exponent < DOUBLE_MANTISSA_BITS) {
        u64 dropped = (1UL << (DOUBLE_MANTISSA_BITS - exponent)) - 1;
        u64 mantissa = raw & DOUBLE_MANTISSA_MASK;
        if ((mantissa & dropped) == dropped) {
            bits.u = (raw & ~DOUBLE_MANTISSA_MASK) | (mantissa & ~dropped & DOUBLE_MANTISSA_MASK);
            value = bits.d;
            value += 1.0;
        } else {
            bits.u = (raw & ~DOUBLE_MANTISSA_MASK) | (mantissa & ~dropped & DOUBLE_MANTISSA_MASK);
            value = bits.d;
        }
    }
    return value;
}

extern "C" float GTrunc__Ff(float value)
{
    union { float f; unsigned u; } bits;
    bits.f = value;
    unsigned raw = bits.u;
    int exponent = (int)((raw >> FLOAT_MANTISSA_BITS) & 0xFF) - FLOAT_EXPONENT_BIAS;
    if (exponent < 0)
        return 0.0f;
    if (exponent < FLOAT_MANTISSA_BITS) {
        int dropped = (int)((1UL << (FLOAT_MANTISSA_BITS - exponent)) - 1);
        unsigned mantissa = raw & FLOAT_MANTISSA_MASK;
        if ((mantissa & dropped) == dropped) {
            bits.u = (raw & ~FLOAT_MANTISSA_MASK) | (mantissa & ~dropped & FLOAT_MANTISSA_MASK);
            value = bits.f;
            value += 1.0f;
        } else {
            bits.u = (raw & ~FLOAT_MANTISSA_MASK) | (mantissa & ~dropped & FLOAT_MANTISSA_MASK);
            value = bits.f;
        }
    }
    return value;
}

extern "C" float fmodf(float, float);

// The remainder of value by modulus, in 0 to modulus.
float GModPositive(float value, float modulus)
{
    float remainder = fmodf(value, modulus);
    if (remainder < 0.0f)
        remainder = remainder + modulus;
    return remainder;
}

extern "C" {
// Fits the quadratic that is atZero at 0, atOne at 1 and atEnd at end.
void FitClq__FffffP3CLQ(CLQ *clq, f32 atZero, f32 atOne, f32 end, f32 atEnd) {
    f32 delta;
    f32 curvature;

    delta = atOne - atZero;
    clq->constant = atZero;
    curvature = (((atEnd - atZero) / end) - delta) / (end - 1.0f);
    clq->square = curvature;
    clq->linear = (f32) (delta - curvature);
}
}

extern "C" {
typedef struct LM {
    f32 low;
    f32 high;
} LM;

// Whether a value lies inside a range, its ends left out.
s32 FCheckLm__FP2LMf(LM *range, f32 value) {
    s32 result;

    result = 0;
    if ((range->low < value) && (value < range->high)) {
        result = 1;
    }
    return result;
}
}

INCLUDE_ASM(0X11D940);

struct LM_11D948 { float low; float high; };

float GLimitLm(LM_11D948 *range, float value)
{
    if (value < range->low)
        return range->low;
    if (range->high < value)
        return range->high;
    return value;
}

extern "C" float RadNormalize__Ff_11D978(float);

extern "C" float GLimitAbs__Fff_11D978(float, float);

// Limits an angle to a range of angles (low, high).
float RadLimitLm(float *range, float angle) {
    float low = range[0];
    float high = range[1];
    float center = (high + low) * 0.5f;
    float half = (high - low) * 0.5f;
    float offset = RadNormalize__Ff_11D978(angle - center);
    offset = GLimitAbs__Fff_11D978(offset, half);
    return RadNormalize__Ff_11D978(center + offset);
}

extern "C" {
void Force__FPv(void *object) {

}
}

static inline float MaxOf(float a, float b) { return b > a ? b : a; }

static inline float MinOf(float a, float b) { return b < a ? b : a; }

static inline float Clamp(float value, float low, float high) {
    if (value < low) return low;
    if (high < value) return high;
    return value;
}

struct Point { float x, y; };

// Three samples around a minimum (middle is the lowest) and the two halfway between them.
struct Bracket { Point left, leftHalf, middle, rightHalf, right; };

#define MINIMIZE_LAST_HALVING 9

typedef float (*Objective)(void *, float);

// Finds where the function is lowest near start: walks downhill by step until the minimum is bracketed, then halves the
// bracket ten times.
extern "C" void MinimizeRange__FPFPvf_fPvffffPfT6(Objective function, void *context, float start, float step,
                                                   float low, float high, float *outX, float *outY) {
    Bracket bracket;
    start = Clamp(start, low, high);
    bracket.left.x = MaxOf(low, start - step);
    bracket.left.y = function(context, bracket.left.x);
    bracket.middle.x = start;
    bracket.middle.y = function(context, start);
    bracket.right.x = MinOf(high, start + step);
    bracket.right.y = function(context, bracket.right.x);
    int iteration;
    while (1) {
        if (bracket.left.y < bracket.middle.y) {
            bracket.right = bracket.middle;
            bracket.middle = bracket.left;
            bracket.left.x = MaxOf(low, bracket.middle.x + bracket.middle.x - bracket.right.x);
            bracket.left.y = function(context, bracket.left.x);
            continue;
        }
        if (bracket.right.y < bracket.middle.y) {
            bracket.left = bracket.middle;
            bracket.middle = bracket.right;
            bracket.right.x = MinOf(high, bracket.middle.x + bracket.middle.x - bracket.left.x);
            bracket.right.y = function(context, bracket.right.x);
            continue;
        }
        break;
    }
    for (iteration = MINIMIZE_LAST_HALVING; iteration >= 0; iteration--) {
        bracket.leftHalf.x = (bracket.left.x + bracket.middle.x) * 0.5f;
        bracket.leftHalf.y = function(context, bracket.leftHalf.x);
        bracket.rightHalf.x = (bracket.middle.x + bracket.right.x) * 0.5f;
        bracket.rightHalf.y = function(context, bracket.rightHalf.x);
        if (bracket.leftHalf.y < bracket.middle.y) {
            if (bracket.leftHalf.y < bracket.rightHalf.y) {
                bracket.right = bracket.middle;
                bracket.middle = bracket.leftHalf;
            } else {
                bracket.left = bracket.middle;
                bracket.middle = bracket.rightHalf;
            }
        } else {
            if (bracket.middle.y <= bracket.rightHalf.y) {
                bracket.left = bracket.leftHalf;
                bracket.right = bracket.rightHalf;
            } else {
                bracket.left = bracket.middle;
                bracket.middle = bracket.rightHalf;
            }
        }
    }
    if (outX) *outX = bracket.middle.x;
    if (outY) *outY = bracket.middle.y;
}

INCLUDE_ASM(0X11DCD0);

extern "C" {
struct ColorU8 { unsigned char red; unsigned char green; unsigned char blue; };

struct ColorFloat { float red; float green; float blue; };

void UnpackColorU8ToVec_11dcd8(struct ColorU8 *source, struct ColorFloat *target) {
    target->red = (float)source->red * BYTE_TO_UNIT;
    target->green = (float)source->green * BYTE_TO_UNIT;
    target->blue = (float)source->blue * BYTE_TO_UNIT;
}
}

struct Color { float red; float green; float blue; };

extern "C" void PackColorVecToU8_11dd30(Color *color, int alpha, u8 *out) {
    out[0] = (int)(color->red * UNIT_TO_BYTE + 0.5f);
    out[1] = (int)(color->green * UNIT_TO_BYTE + 0.5f);
    out[2] = (int)(color->blue * UNIT_TO_BYTE + 0.5f);
    out[3] = alpha;
}

extern "C" float floorf(float);

static inline float GClamp(float value, float low, float high)
{
    if (value < low)
        return low;
    if (high < value)
        return high;
    return value;
}

#define FULL_CIRCLE_DEGREES 360.0f
#define SECTOR_DEGREES 60.0f

// Hue in degrees, saturation and value in 0 to 1, to red, green and blue in 0 to 1.
void ConvertHsvToRgb(VECTOR *hsv, VECTOR *rgb)
{
    float hue = hsv->x >= 0.0f ? GClamp(hsv->x, 0.0f, FULL_CIRCLE_DEGREES) : -1.0f;
    float saturation = GClamp(hsv->y, 0.0f, 1.0f);
    float value = GClamp(hsv->z, 0.0f, 1.0f);
    if (saturation == 0.0f) {
        rgb->x = value;
        rgb->y = value;
        rgb->z = value;
        return;
    }
    if (hue == FULL_CIRCLE_DEGREES)
        hue = 0.0f;
    hue *= 1.0f / SECTOR_DEGREES;
    int sector = (int)floorf(hue);
    float fraction = hue - sector;
    float low = value * (1.0f - saturation);
    float falling = value * (1.0f - saturation * fraction);
    float rising = value * (1.0f - saturation * (1.0f - fraction));
    switch (sector) {
    case 0:
    case 6:
        rgb->x = value; rgb->y = rising; rgb->z = low;
        break;
    case 1:
        rgb->x = falling; rgb->y = value; rgb->z = low;
        break;
    case 2:
        rgb->x = low; rgb->y = value; rgb->z = rising;
        break;
    case 3:
        rgb->x = low; rgb->y = falling; rgb->z = value;
        break;
    case 4:
        rgb->x = rising; rgb->y = low; rgb->z = value;
        break;
    case 5:
        rgb->x = value; rgb->y = low; rgb->z = falling;
        break;
    }
}

struct V4_11DFA0 { float x, y, z, w; } __attribute__((aligned(16)));

extern "C" void ConvertHsvToRgb__FP6VECTORT0_11DFA0(V4_11DFA0 *, float *);

// The same with saturation, value and the result in 0 to 255.
extern "C" void ConvertUserHsvToUserRgb__FP6VECTORT0(QW *userHsv, float *userRgb) {
    V4_11DFA0 hsv;
    *(QW *)&hsv = *userHsv;
    hsv.y *= BYTE_TO_UNIT;
    hsv.z *= BYTE_TO_UNIT;
    ConvertHsvToRgb__FP6VECTORT0_11DFA0(&hsv, userRgb);
    userRgb[0] = userRgb[0] * UNIT_TO_BYTE;
    userRgb[1] = userRgb[1] * UNIT_TO_BYTE;
    userRgb[2] = userRgb[2] * UNIT_TO_BYTE;
}

INCLUDE_ASM(0X11E020);

extern "C" {
struct SLOTHEAP;

struct SLOTHEAP *CreateSlotheapSwAlign(struct SLOTHEAP *heap, s32 slotSize, s32 slotCount, s32 alignment);

// The node heaps every module shares, and how many modules have asked for each.
extern s32 B_002DD2E0; // pairs
extern s32 B_002DD2E4; // varbs
extern s32 B_002DD2E8; // frames
extern s32 B_002DD2EC; // procedures
extern s32 B_002DD2F0; // sidebags
extern s32 B_002DD2F4; // methods

extern struct SLOTHEAP B_004520A8;
extern struct SLOTHEAP B_004520D0;
extern struct SLOTHEAP B_004520F8;
extern struct SLOTHEAP B_00452120;
extern struct SLOTHEAP B_00452148;
extern struct SLOTHEAP B_00452170;

#define DEFAULT_INIT_PRIORITY 0xFFFF
#define NODE_HEAP_ALIGNMENT 0x10

// The module's static initializer: the first module to run creates the shared node heaps.
void StaticInitSlotheaps_11e040(s32 initialize, s32 priority) {
    if ((priority == DEFAULT_INIT_PRIORITY) && (initialize != 0)) {
        if (++B_002DD2E0 == 1) {
            CreateSlotheapSwAlign(&B_004520A8, PAIR_SIZE, 0x2000, NODE_HEAP_ALIGNMENT);
        }
        if (++B_002DD2E4 == 1) {
            CreateSlotheapSwAlign(&B_004520D0, VARB_SIZE, 0x800, NODE_HEAP_ALIGNMENT);
        }
        if (++B_002DD2E8 == 1) {
            CreateSlotheapSwAlign(&B_004520F8, FRAME_SIZE, 0x200, NODE_HEAP_ALIGNMENT);
        }
        if (++B_002DD2EC == 1) {
            CreateSlotheapSwAlign(&B_00452120, PROC_SIZE, 0x800, NODE_HEAP_ALIGNMENT);
        }
        if (++B_002DD2F0 == 1) {
            CreateSlotheapSwAlign(&B_00452148, SIDEBAG_SIZE, 0xC8, NODE_HEAP_ALIGNMENT);
        }
        if (++B_002DD2F4 == 1) {
            CreateSlotheapSwAlign(&B_00452170, METHOD_SIZE, 0x100, NODE_HEAP_ALIGNMENT);
        }
    }
}
}

extern "C" {
void StaticInitSlotheaps_11e040_11E178(s32 initialize, s32 priority);

void func_0011E178(void) {
    StaticInitSlotheaps_11e040_11E178(1, DEFAULT_INIT_PRIORITY);
}
}
