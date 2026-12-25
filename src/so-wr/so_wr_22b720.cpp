// SPDX-License-Identifier: GPL-3.0-or-later
// WR, the water-ripple object: warps (circle waves and noise-driven bends) that move the vertices of the objects bound to it.
// Retail 0X22B720-0X22C818: one source file, its end from the constructor list (config/us/whole_files.tsv).
#include "splicesizes.h"
#include "types.h"
#include "clock.h"
#include "lo.h"
#include "grfentry.h"
#include "sly2.h"
#include "include_asm.h"
#include "xf.h"
#include "matrix3q.h"
#include "vu0inline.h"
#include "clq.h"
#include "ps2inline.h"

#define STATIC_INIT_PRIORITY 0xFFFF // the priority g++ gives static constructors without one
#define TURN 6.2831855f // radians
#define NO_PENDING_WARP (-1)
#define MAX_NOISE_OCTAVES 4
#define MAX_RUN_VERTICES 256
#define WR_FLAG_SET 2
#define WRBG_NEXT_OFFSET 0xA0 // WRBG::pwrbgNext, the link of WR::list

enum WarpKind {
    WARP_KIND_CIRCLE = 0,
    WARP_KIND_BEND = 1
};

/* how a bend group's vertices are weighted (WRBG::weighting): fully, by distance from a point or an axis, or along one axis */
enum WeightKind {
    WEIGHT_FULL = -1,
    WEIGHT_BY_DISTANCE = 0,
    WEIGHT_AROUND_Z = 1,
    WEIGHT_AROUND_Y = 2,
    WEIGHT_AROUND_X = 3,
    WEIGHT_ALONG_X = 4,
    WEIGHT_ALONG_Y = 5,
    WEIGHT_ALONG_Z = 6
};

/* a circle warp: a wave that moves vertices around an ellipse as it passes along pos */
struct WARP {
    /* 0x00 */ s32 kind; /* WarpKind */
    /* 0x04 */ s32 id;
    u8 unknown_0x8[8];
    /* 0x10 */ QW pos;        /* the direction the wave runs in */
    /* 0x20 */ QW dposCos;    /* UpdateWrMatrixes: the circle's offset, cosine and sine axes */
    /* 0x30 */ QW duvCos;     /* and the same for its texture coordinates */
    /* 0x40 */ QW dposSin;
    /* 0x50 */ QW duvSin;
    /* 0x60 */ s32 state;     /* the first of its two words in a vertex's state vector: two circle warps share one */
    /* 0x64 */ f32 frequency; /* SetWrWavelength stores 1/wavelength here, GetWrWavelength reads it (through PwreGetWrCircle) */
    /* 0x68 */ f32 frq;       /* UpdateWrMatrixes: turns per second and the phase in turns */
    /* 0x6C */ f32 phase;
    u8 unknown_0x70[0x60];
};

/* one octave of a noise */
struct ONZE { float amplitude, frequency, phase, randomness; };

/* a noise between two values: the weighted mean of its octaves, biased */
struct ONZ { float low, high, bias; int octaveCount; ONZE octaves[MAX_NOISE_OCTAVES]; };

/* a bend warp: a rotation about an axis that itself swivels, both angles driven by noise */
struct BENDWARP {
    /* 0x00 */ s32 kind; /* WarpKind */
    u8 unknown_0x4[0xC];
    /* 0x10 */ s128 bendAxis;
    /* 0x20 */ s128 swivelAxis;
    /* 0x30 */ ONZ bendNoise;
    /* 0x80 */ ONZ swivelNoise;
};

/* WR, the water-ripple object (an LO of 0x990 bytes): up to eight warps, circle or bend, in one 0xD0-byte array. */
struct WR : LO {
    /* 0x50 */ f32 updateTime; /* the clock at the last UpdateWrMatrixes; func_0022B720 sets -1.0 */
    /* 0x54 */ s32 cwre;       /* PwreGetWrCur tests it; AddWrCircleWarp, AddWrBendWarp count the warps in it */
    /* 0x58 */ s32 idNext;     /* AddWrCircleWarp hands out ids from it; AddWrBendWarp counts it up the same way */
    /* 0x5C */ s32 idPending;  /* the circle warp whose state vectors have two words free, -1 for none */
    union {
        WARP awarp[8];             /* AddWrCircleWarp */
        BENDWARP abendwarp[8];     /* AddWrBendWarp */
    };
    /* 0x6E0 */ s32 iwreCur; /* func_0022B720 sets -1; AddWrCircleWarp, AddWrBendWarp step it; PwreGetWrCur indexes with it */
    u8 unknown_0x6E4[0xC];
    /* 0x6F0 */ MATRIX4 amatDpos[4]; /* UpdateWrMatrixes: the warps' position and texture rows */
    /* 0x7F0 */ MATRIX4 amatDuv[4];
    /* 0x8F0 */ u8 list[0xC];        /* func_0022B720 starts it with InitSl; func_0022B7A0 appends */
    /* 0x8FC */ s32 fValuesChanged;  /* PwreGetWrCur sets it on a write access */
    u8 unknown_0x900[0x90];
};

extern "C" void InitLo(LO *);

extern "C" void InitSl(u8 *, s32);

extern "C" void func_001A6CA8(WR *, s32);

// Initializes a WR.
extern "C" void func_0022B720(WR *wr) {
    s32 flags;
    InitLo(wr);
    wr->idPending = NO_PENDING_WARP;
    wr->iwreCur = -1;
    wr->updateTime = -1.0f;
    InitSl(wr->list, WRBG_NEXT_OFFSET);
    func_001A6CA8(wr, 1);
    flags = (s32)wr->grfSw;
    if ((flags ^ 1) & 1) {
        wr->pgrfentry->grf |= WR_FLAG_SET;
        return;
    }
    wr->grfSw = (u32)(flags | WR_FLAG_SET);
}

struct SL { u8 unknown_0x0[0xC]; void *owner; };

extern "C" void AppendSlEntry(u8 *, SL *);

// Binds a bend group to the WR.
void func_0022B7A0(WR *wr, SL *entry)
{
    AppendSlEntry(wr->list, entry);
    entry->owner = wr;
}

/* the part of a glob a bend group works on: its transform and, when it has one, a matrix applied after it */
struct WRGLOB {
    u8 unknown_0x0[0x4];
    /* 0x4 */ XF *pxf;
    /* 0x8 */ MATRIX4 *pdmat;
};

union VU_VECTOR { QW q; float v[4]; };

/* a run of vertices of a bend group: their rest positions and, per warp id, the state vector of each */
struct WRBSG {
    /* 0x0 */ s32 cpos;
    /* 0x4 */ QW *apos;
    /* 0x8 */ VU_VECTOR *aavecState[4];
    /* 0x18 */ WRBSG *pwrbsgNext;
};

/* a bend group, an entry of WR::list (0xB0 or more bytes, linked at 0xA0): how strongly the warps bend each vertex */
struct WRBG {
    /* 0x00 */ LO *plo;
    /* 0x04 */ WRGLOB *pglob;
    u8 unknown_0x8[0x28];
    /* 0x30 */ s32 weighting;     /* WeightKind */
    /* 0x34 */ f32 firstDistance; /* the weight runs linearly from firstWeight here to lastWeight at lastDistance */
    /* 0x38 */ f32 firstWeight;
    /* 0x3C */ f32 lastDistance;
    /* 0x40 */ f32 lastWeight;
    /* 0x50 */ MATRIX4 mat;
    /* 0x90 */ WRBSG *pwrbsgFirst;
    u8 unknown_0x94[0xC];
    /* 0xA0 */ WRBG *pwrbgNext;
};

extern "C" MATRIX4 InvertMatrix4Affine(const MATRIX4 *);

extern "C" void CopyAb__FPvT0Ui(void *, const void *, unsigned int);

extern "C" QW ConvertAloPos(LO *, LO *, QW);

extern "C" float RadNormalize__Ff(float);

extern "C" void CalculateSinCos__FfPfT1(float, float *, float *);

extern "C" QW g_2a2da0;

extern "C" QW g_2a2db0;

extern "C" QW g_2a2dc0;

extern "C" QW g_2a2dd0;

MATRIX4 operator*(const MATRIX4 &, const MATRIX4 &);

static inline float GMin(float a, float b) { return a < b ? a : b; }

static inline float GMax(float a, float b) { return a > b ? a : b; }

static inline void SetIdentity(MATRIX4 *pmat)
{
    memset(pmat, 0, sizeof(MATRIX4));
    pmat->mat[3][3] = 1.0f;
    pmat->mat[2][2] = 1.0f;
    pmat->mat[1][1] = 1.0f;
    pmat->mat[0][0] = 1.0f;
}

static inline float GEvaluateClq(CLQ *pclq, float g)
{
    return pclq->g0 + g * (pclq->g1 + g * pclq->g2);
}

static inline float GLimitLm(LM *plm, float g)
{
    float gMin = plm->gMin;
    float gMax = plm->gMax;
    if (g < gMin)
        return gMin;
    if (gMax < g)
        return gMax;
    return g;
}

static inline float LengthVector(QW v)
{
    return LaneX(SqrtX(SquaredLength(v)));
}

static inline QW NormalizeVector(QW v)
{
    return ScaleByReciprocalX(v, SqrtX(DotProduct(v, v)));
}

// Computes what each warp needs to know of each vertex, in the vertex's state vectors: its weight times the cosine and sine of its
// phase in a circle wave, or its weighted offset from the point a bend turns about.
void UpdateWrStateVectors(WR *wr)
{
    for (WRBG *group = *(WRBG **)wr->list; group != 0; group = group->pwrbgNext) {
        MATRIX4 mat;
        CLQ clq;
        LM lm;
        QW bendPosition;
        if (group->weighting == WEIGHT_FULL) {
            SetIdentity(&mat);
            bendPosition = g_2a2dd0;
        } else {
            mat = group->mat;
            lm.gMin = GMin(group->firstWeight, group->lastWeight);
            lm.gMax = GMax(group->firstWeight, group->lastWeight);
            clq.g1 = (group->firstWeight - group->lastWeight) / (group->firstDistance - group->lastDistance);
            clq.g0 = group->firstWeight - clq.g1 * group->firstDistance;
            clq.g2 = 0.0f;
            switch (group->weighting) {
            case WEIGHT_ALONG_X:
                bendPosition = VectorScaleX(g_2a2da0, VectorHolderFromFloat((group->firstDistance + group->lastDistance) * 0.5f).m_q);
                break;
            case WEIGHT_ALONG_Y:
                bendPosition = VectorScaleX(g_2a2db0, VectorHolderFromFloat((group->firstDistance + group->lastDistance) * 0.5f).m_q);
                break;
            case WEIGHT_ALONG_Z:
                bendPosition = VectorScaleX(g_2a2dc0, VectorHolderFromFloat((group->firstDistance + group->lastDistance) * 0.5f).m_q);
                break;
            default:
                bendPosition = g_2a2dd0;
                break;
            }
            MATRIX4 inverse;
            inverse = InvertMatrix4Affine(&mat);
            bendPosition = TransformPoint(bendPosition, inverse.row[0], inverse.row[1], inverse.row[2], inverse.row[3]);
            if (group->pglob->pdmat != 0)
                mat = group->mat * *group->pglob->pdmat;
        }
        for (WRBSG *run = group->pwrbsgFirst; run != 0; run = run->pwrbsgNext) {
            QW positions[MAX_RUN_VERTICES];
            float weights[MAX_RUN_VERTICES];
            CopyAb__FPvT0Ui(positions, run->apos, run->cpos * sizeof(QW));
            QW *positionsEnd = &positions[run->cpos];
            QW *position;
            float *weight;
            for (position = positions, weight = weights; position < positionsEnd; position++, weight++) {
                VU_VECTOR pos;
                float g;
                pos.q = TransformPoint(*position, mat.row[0], mat.row[1], mat.row[2], mat.row[3]);
                switch (group->weighting) {
                case WEIGHT_FULL:
                default:
                    *weight = 1.0f;
                    continue;
                case WEIGHT_BY_DISTANCE:
                    g = LengthVector(pos.q);
                    break;
                case WEIGHT_AROUND_Z:
                    pos.v[2] = 0.0f;
                    g = LengthVector(pos.q);
                    break;
                case WEIGHT_AROUND_Y:
                    pos.v[1] = 0.0f;
                    g = LengthVector(pos.q);
                    break;
                case WEIGHT_AROUND_X:
                    pos.v[0] = 0.0f;
                    g = LengthVector(pos.q);
                    break;
                case WEIGHT_ALONG_X:
                    g = pos.v[0];
                    break;
                case WEIGHT_ALONG_Y:
                    g = pos.v[1];
                    break;
                case WEIGHT_ALONG_Z:
                    g = pos.v[2];
                    break;
                }
                *weight = GLimitLm(&lm, GEvaluateClq(&clq, g));
            }
            MATRIX4 matWorld;
            matWorld = group->pglob->pxf->matWorld;
            if (group->pglob->pdmat != 0)
                matWorld = matWorld * *group->pglob->pdmat;
            QW bendWorldPosition = ConvertAloPos(group->plo, 0, bendPosition);
            for (int warpIndex = 0; warpIndex < wr->cwre; warpIndex++) {
                WARP *warp = &wr->awarp[warpIndex];
                VU_VECTOR *stateVector = run->aavecState[warp->id];
                for (position = positions, weight = weights; position < positionsEnd; position++, stateVector++, weight++) {
                    VU_VECTOR pos;
                    QW vertexPosition = TransformPoint(*position, matWorld.row[0], matWorld.row[1], matWorld.row[2], matWorld.row[3]);
                    pos.q = VectorCopy(vertexPosition);
                    int stateWord; // the warp's next free state word; indexing by constants scores 41 (circle) and 61 (bend)
                    switch (warp->kind) {
                    case WARP_KIND_CIRCLE: {
                        float sine, cosine;
                        stateWord = warp->state;
                        float distanceAlong = LaneX(DotProduct(pos.q, NormalizeVector(warp->pos)));
                        float radiansPerUnit = warp->frequency * TURN;
                        float rad = distanceAlong * radiansPerUnit;
                        CalculateSinCos__FfPfT1(RadNormalize__Ff(rad), &sine, &cosine);
                        stateVector->v[stateWord++] = cosine * *weight;
                        stateVector->v[stateWord++] = sine * *weight;
                        break;
                    }
                    case WARP_KIND_BEND: {
                        VU_VECTOR dpos;
                        dpos.q = VectorSub(vertexPosition, bendWorldPosition);
                        stateWord = 0;
                        stateVector->v[stateWord++] = *weight * dpos.v[0];
                        stateVector->v[stateWord++] = *weight * dpos.v[1];
                        stateVector->v[stateWord++] = *weight * dpos.v[2];
                        stateVector->v[stateWord++] = 1.0f;
                        break;
                    }
                    }
                }
            }
        }
    }
    wr->fValuesChanged = 0;
}

INCLUDE_ASM(0X22BE00);

// A pseudo-random value from 0 to 1 for an integer.
float UNoise(int n)
{
    n = (n << 13) ^ n;
    n = (n * (n * n * 0x3D73 + 0xC0AE5) + 0x5208DD0D) & 0x7FFFFFFF;
    return (float)n * 4.656613e-10f;
}

float UNoise_22BE60(int);

// A smooth noise over time: a wave between 0 and 1 whose peaks and troughs are moved toward each other at random, by up to randomness.
float UNoise_22BE60(float frequency, float phase, float randomness)
{
    float position = (frequency + frequency) * g_2dded0.t + phase;
    int lattice = (int)position;
    float left = UNoise_22BE60(lattice);
    float right = UNoise_22BE60(lattice + 1);
    if (lattice & 1) {
        left = left * randomness;
        right = randomness * (right - 1.0f) + 1.0f;
    } else {
        right = right * randomness;
        left = randomness * (left - 1.0f) + 1.0f;
    }
    float fraction = position - (float)lattice;
    fraction = fraction * fraction * (3.0f - (fraction + fraction));
    return left + fraction * (right - left);
}

extern "C" {
// Bends the 0 to 1 range so that 0.5 maps to bias.
f32 UBias__Fff(f32 value, f32 bias) {
    return value / ((((1.0f / bias) - 2.0f) * (1.0f - value)) + 1.0f);
}
}

float UNoise_22BF70(float, float, float);

extern "C" float UBias__Fff_22BF70(float, float);

// The noise's value now.
float GFromOnz(ONZ *noise)
{
    int index = 0;
    float noiseSum = 0.0f;
    float amplitudeSum = 0.0f;
    if (noise->octaveCount > 0) {
        ONZE *octave = noise->octaves;
        do {
            index++;
            float value = UNoise_22BF70(octave->frequency, octave->phase, octave->randomness);
            float amplitude = octave->amplitude;
            octave++;
            noiseSum += amplitude * value;
            amplitudeSum += amplitude;
        } while (index < noise->octaveCount);
    }
    float fraction = UBias__Fff_22BF70(noiseSum / amplitudeSum, noise->bias);
    return noise->low + fraction * (noise->high - noise->low);
}

/* WR under the name the symbols of the next functions carry */
struct WR_22C028 : WR {
};

/* a rotation read back by its floats */
union MATRIX4ROWS { MATRIX3Q rows; f32 mat[3][4]; };

extern "C" void UpdateLo(LO *);

extern "C" float RadNormalize__Ff(float);

extern "C" void CalculateSinCos__FfPfT1(float rad, float *pgSin, float *pgCos);

extern "C" MATRIX3Q LoadRotateMatrixRad(QW axis, float rad);

void UpdateWrStateVectors(WR_22C028 *);

float GFromOnz(ONZ *);

static inline QW VectorNormalize(QW v)
{
    return ScaleByReciprocalX(v, SqrtX(SquaredLength(v)));
}

/* a * gA + b * gB in every lane */
static inline QW BlendAxes(const QW &a, float gA, const QW &b, float gB)
{
    VectorHolder scaleA = VectorHolderFromValue(gA);
    QW axisA = a;
    VectorHolder scaleB = VectorHolderFromValue(gB);
    return BlendX(scaleA.m_q, axisA, scaleB.m_q, b);
}

static inline void SetMatrixRowXyz(MATRIX4 *pmat, int row, const VECTOR &vec)
{
    float *pg = pmat->mat[row];
    pg[0] = vec.x;
    pg[1] = vec.y;
    pg[2] = vec.z;
}

static inline void SetMatrixRowXy(MATRIX4 *pmat, int row, const VECTOR &vec)
{
    float *pg = pmat->mat[row];
    pg[0] = vec.x;
    pg[1] = vec.y;
}

/* the circle warp's two rows: its axes turned by the angle, and by a quarter turn more */
static inline void SetCircleRows(WARP *warp, MATRIX4 *positionRows, MATRIX4 *textureRows, float cosine, float sine)
{
    VECTOR dpos;
    VECTOR duv;
    int row = warp->state;
    *(QW *)&dpos = BlendAxes(warp->dposCos, cosine, warp->dposSin, sine);
    SetMatrixRowXyz(positionRows, row, dpos);
    *(QW *)&dpos = BlendAxes(warp->dposCos, -sine, warp->dposSin, cosine);
    SetMatrixRowXyz(positionRows, row + 1, dpos);
    *(QW *)&duv = BlendAxes(warp->duvCos, cosine, warp->duvSin, sine);
    SetMatrixRowXy(textureRows, row, duv);
    *(QW *)&duv = BlendAxes(warp->duvCos, -sine, warp->duvSin, cosine);
    SetMatrixRowXy(textureRows, row + 1, duv);
}

// Once per clock tick: turns the warps into the matrix rows that, times a vertex's state vector, give its offset.
void UpdateWrMatrixes(WR_22C028 *wr)
{
    UpdateLo(wr);
    if (g_2dded0.t == wr->updateTime)
        return;
    if (wr->fValuesChanged)
        UpdateWrStateVectors(wr);
    for (int warpIndex = 0; warpIndex < wr->cwre; warpIndex++) {
        WARP *warp = &wr->awarp[warpIndex];
        MATRIX4 *positionRows = &wr->amatDpos[warp->id];
        MATRIX4 *textureRows = &wr->amatDuv[warp->id];
        switch (warp->kind) {
        case WARP_KIND_CIRCLE: {
            float sine, cosine;
            CalculateSinCos__FfPfT1(RadNormalize__Ff((g_2dded0.t * warp->frq + warp->phase) * TURN), &sine, &cosine);
            SetCircleRows(warp, positionRows, textureRows, cosine, sine);
            break;
        }
        case WARP_KIND_BEND: {
            BENDWARP *bend = (BENDWARP *)warp;
            MATRIX4ROWS mat;
            MATRIX3Q swivel;
            VECTOR axis;
            float bendAngle = GFromOnz(&bend->bendNoise);
            float swivelAngle = GFromOnz(&bend->swivelNoise);
            swivel = LoadRotateMatrixRad(VectorNormalize(bend->swivelAxis), swivelAngle);
            *(QW *)&axis = TransformVector(VectorNormalize(bend->bendAxis), swivel.row[0], swivel.row[1], swivel.row[2]);
            mat.rows = LoadRotateMatrixRad(VectorNormalize(*(QW *)&axis), bendAngle);
            positionRows->mat[0][0] = mat.mat[0][0] - 1.0f;
            positionRows->mat[0][1] = mat.mat[0][1];
            positionRows->mat[0][2] = mat.mat[0][2];
            positionRows->mat[1][0] = mat.mat[1][0];
            positionRows->mat[1][1] = mat.mat[1][1] - 1.0f;
            positionRows->mat[1][2] = mat.mat[1][2];
            positionRows->mat[2][0] = mat.mat[2][0];
            positionRows->mat[2][1] = mat.mat[2][1];
            positionRows->mat[2][2] = mat.mat[2][2] - 1.0f;
            break;
        }
        }
    }
    wr->updateTime = g_2dded0.t;
}

extern "C" QW g_2a2da0;

// Adds a circle warp. Two of them share one state vector: the second takes the id the first left pending.
extern "C" void AddWrCircleWarp__FP2WR(WR *wr)
{
    WARP *warp = &wr->awarp[wr->cwre++];
    wr->iwreCur += 1;
    warp->kind = WARP_KIND_CIRCLE;
    warp->pos = g_2a2da0;
    int pending = wr->idPending;
    if (pending >= 0) {
        warp->id = pending;
        wr->idPending = NO_PENDING_WARP;
        warp->state = 2;
        return;
    }
    warp->id = wr->idNext++;
    wr->idPending = warp->id;
    warp->state = 0;
}

extern "C" s128 g_2a2db0;

extern "C" s128 g_2a2dc0;

// Adds a bend warp.
extern "C" void AddWrBendWarp__FP2WR(WR *wr) {
    BENDWARP *warp = &wr->abendwarp[wr->cwre++];
    wr->iwreCur++;
    warp->kind = WARP_KIND_BEND;
    warp->bendAxis = g_2a2db0;
    warp->swivelAxis = g_2a2dc0;
    warp->bendNoise.bias = 0.5f;
    warp->swivelNoise.bias = 0.5f;
    wr->idNext = wr->idNext + 1;
}

enum ENSK { ENSK_Get, ENSK_Set };

enum WREK { WREK_CIRCLE, WREK_BEND }; // WarpKind

// The warp added last, 0 when there is none; asking for it to set a value marks the state vectors stale.
void *PwreGetWrCur(WR *wr, ENSK access, WREK kind)
{
    if (wr->cwre == 0)
        return 0;
    if (access == ENSK_Set)
        wr->fValuesChanged = access;
    return &wr->awarp[wr->iwreCur];
}

extern "C" void* PwreGetWrCur_22C4D8(void* wr, int access, int kind);

void* PwreGetWrCircle__FP2WR4ENSK(void* wr, int access)
{
    return PwreGetWrCur_22C4D8(wr, access, WREK_CIRCLE);
}

extern "C" void *PwreGetWrCur__FP2WR4ENSK4WREK_22C4F8(void* wr, int access, int kind);

void* PwreGetWrBend__FP2WR4ENSK(void* wr, int access)
{
    return PwreGetWrCur__FP2WR4ENSK4WREK_22C4F8(wr, access, WREK_BEND);
}

extern "C" WARP *PwreGetWrCircle__FP2WR4ENSK_22C518(WR *, s32);

extern "C" void SetWrWavelength__FP2WRf(WR *wr, f32 wavelength) {
    WARP *warp = PwreGetWrCircle__FP2WR4ENSK_22C518(wr, ENSK_Set);

    if (wavelength == 0.0f) {
        warp->frequency = 0.0f;
    } else {
        warp->frequency = 1.0f / wavelength;
    }
}

extern "C" WARP *PwreGetWrCircle__FP2WR4ENSK_22C570(WR *, int);

extern "C" f32 GetWrWavelength__FP2WRPf(WR *wr, f32 *) {
    f32 frequency = PwreGetWrCircle__FP2WR4ENSK_22C570(wr, ENSK_Set)->frequency;
    f32 wavelength = 0.0f;
    if (frequency != 0.0f) {
        wavelength = 1.0f / frequency;
    }
    return wavelength;
}

// Adds an octave to a noise; one that has four keeps them.
void AddOnzOnze(ONZ *noise, float amplitude, float frequency, float phase, float randomness)
{
    unsigned count = noise->octaveCount;
    if (count < MAX_NOISE_OCTAVES) {
        noise->octaveCount = count + 1;
        ONZE *octave = &noise->octaves[count];
        octave->amplitude = amplitude;
        octave->frequency = frequency;
        octave->phase = phase;
        octave->randomness = randomness;
    }
}

extern "C" void AddOnzOnze__FP3ONZffff_22C5F0(ONZ *, f32, f32, f32, f32);

extern "C" BENDWARP *PwreGetWrBend__FP2WR4ENSK_22C5F0(WR *, s32);

extern "C" void AddWrBendNoise(WR *wr, f32 amplitude, f32 frequency, f32 phase, f32 randomness) {
    AddOnzOnze__FP3ONZffff_22C5F0(&PwreGetWrBend__FP2WR4ENSK_22C5F0(wr, ENSK_Set)->bendNoise, amplitude, frequency, phase, randomness);
}

extern "C" void AddOnzOnze__FP3ONZffff_22C658(ONZ *, f32, f32, f32, f32);

extern "C" BENDWARP *PwreGetWrBend__FP2WR4ENSK_22C658(WR *, s32);

extern "C" void AddWrSwivelNoise(WR *wr, f32 amplitude, f32 frequency, f32 phase, f32 randomness) {
    AddOnzOnze__FP3ONZffff_22C658(&PwreGetWrBend__FP2WR4ENSK_22C658(wr, ENSK_Set)->swivelNoise, amplitude, frequency, phase, randomness);
}

extern "C" {
s32 CreateSlotheapSwAlign(s32 *, s32, s32, s32);
extern s32 B_002DD2E0;
extern s32 B_002DD2E4;
extern s32 B_002DD2E8;
extern s32 B_002DD2EC;
extern s32 B_002DD2F0;
extern s32 B_002DD2F4;
extern s32 B_004520A8;
extern s32 B_004520D0;
extern s32 B_004520F8;
extern s32 B_00452120;
extern s32 B_00452148;
extern s32 B_00452170;

// The static initializer: counts this module in as a user of each script node heap; the first user creates the heap.
void wr__static_initialization_and_destruction_0(s32 initialize, s32 priority) {
    if ((priority == STATIC_INIT_PRIORITY) && (initialize != 0)) {
        if (++B_002DD2E0 == 1) {
            CreateSlotheapSwAlign(&B_004520A8, PAIR_SIZE, 0x2000, 0x10);
        }
        if (++B_002DD2E4 == 1) {
            CreateSlotheapSwAlign(&B_004520D0, VARB_SIZE, 0x800, 0x10);
        }
        if (++B_002DD2E8 == 1) {
            CreateSlotheapSwAlign(&B_004520F8, FRAME_SIZE, 0x200, 0x10);
        }
        if (++B_002DD2EC == 1) {
            CreateSlotheapSwAlign(&B_00452120, PROC_SIZE, 0x800, 0x10);
        }
        if (++B_002DD2F0 == 1) {
            CreateSlotheapSwAlign(&B_00452148, SIDEBAG_SIZE, 0xC8, 0x10);
        }
        if (++B_002DD2F4 == 1) {
            CreateSlotheapSwAlign(&B_00452170, METHOD_SIZE, 0x100, 0x10);
        }
    }
}
}

extern "C" {
s32 wr__static_initialization_and_destruction_0_22C7F8(s32, s32);

void func_0022C7F8(void) {
    wr__static_initialization_and_destruction_0_22C7F8(1, STATIC_INIT_PRIORITY);
}
}
