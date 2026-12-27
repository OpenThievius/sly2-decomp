// SPDX-License-Identifier: GPL-3.0-or-later
// Retail 0X14D470-0X14FAC8: one source file, its end from the constructor list (config/us/whole_files.tsv).
// The camera manager (cm.h's CM): its policies, projection, frustum, fog and camera matrix.
#include "splicesizes.h"
#include "bspzone.h"
#include "bsp.h"
#include "sbi.h"
#include "clock.h"
#include "cm.h"
#include "screen.h"
#include "sly2.h"
#include "types.h"
#include "include_asm.h"
#include "vu0inline.h"
#include "so.h"
#include "jt.h"
#include "sw.h"
#include "ps2inline.h"
#include "vu0class.h"
#include "cplcy.h"
#include "matrix3q.h"
#include "alloc.h"
#include "geom.h"
#include "clq.h"
#include "vu.h"
#include "stackframe.h"
#include "vectorquad.h"
#include "cstackframe.h"
#include "util_splice_bif_api.h"
#include "lsg.h"

#define DEGREES_PER_RADIAN 57.295776f
#define RADIANS_PER_DEGREE 0.017453294f

extern "C" {
void func_0014D470(void *pv) {

}
}

struct JOY;

extern "C" JOY B_002DFC00;

extern "C" JOY B_002E0D00; /* the second controller: bit 0 of g_2dfbc0 picks B_002DFC00, else this one */

extern "C" SW B_003DD490;

extern "C" char D_002BD810[];

extern "C" void ResetCmAdjust__FP2CMP2SOP6CPDEFI_14D478(CM *, CPDEFI *);

extern "C" void AdjustCmCpdefi__FP2CMP2SOfP6CPDEFI_14D478(CM *, SO *, CPDEFI *);

extern "C" float ApproachValueClampingVelocity_14D478(float, float, float, float, SMPA *, float *);

extern "C" float GSmooth__FfffP3SMPPf_14D478(float, float, float, void *, void *);

extern "C" void SetCmFov(CM *, f32);

void RecalcCmFrustrum(CM *);

extern int g_2dfbc0;

/* Runs the current camera policy, then smooths the field of view and the stereo separation. */
extern "C" void UpdateCmLast(CM *pcm)
{
    if (pcm->ccpr > 0) {
        CPLCY *pcplcyPrev = 0;
        SO *psoDone = 0;
        while (pcm->ccpr > 0) {
            CPLCY *pcplcy = pcm->acpr[0].pcplcy;
            if (pcplcy == pcplcyPrev)
                break;
            SO *pso = pcm->acpr[0].psoFocus;
            CPDEFI *pcpdefi;
            if (pso != 0) {
                pcpdefi = &pcm->cpdefi;
                if (pso != psoDone) {
                    pso->GetCpdefi(pcpdefi);
                    if (pcplcyPrev != 0 || pso != pcm->psoCpdefi)
                        ResetCmAdjust__FP2CMP2SOP6CPDEFI_14D478(pcm, pcpdefi);
                    AdjustCmCpdefi__FP2CMP2SOfP6CPDEFI_14D478(pcm, pso, pcpdefi);
                    pcm->psoCpdefi = pso;
                    psoDone = pso;
                }
            } else {
                pcm->psoCpdefi = 0;
                pcpdefi = 0;
                psoDone = 0;
            }
            pcplcy->Update(pcpdefi, (g_2dfbc0 & 1) ? &B_002DFC00 : &B_002E0D00);
            pcplcyPrev = pcplcy;
        }
    }
    if (pcm->fCut != 0) {
        SetCmFov(pcm, pcm->radFovTarget);
    } else {
        float radFovTarget = pcm->radFovTarget;
        float radFov = pcm->radFov;
        if (radFovTarget != radFov) {
            pcm->radFov = ApproachValueClampingVelocity_14D478(radFov, pcm->dradFov, radFovTarget, g_2dded0.dt, &pcm->smpaFov, &pcm->dradFov);
            RecalcCmFrustrum(pcm);
        }
    }
    pcm->fCut = 0;
    if (B_003DD490.field_0x3E38 != 0)
        pcm->sStereo = GSmooth__FfffP3SMPPf_14D478(pcm->sStereo, pcm->sStereoTarget, g_2dded0.field_0x10, D_002BD810, 0);
}

void bevy_camera_cm_14d650(CM *pcm)
{
    for (int icpr = 0; icpr < pcm->ccpr; icpr++)
        pcm->acpr[icpr].pcplcy->Reset();
    pcm->sStereo = 0.0f;
    pcm->sStereoTarget = 10.0f;
}

extern int B_002DDF30;

extern int B_002DDF34;

extern float RO_002BD81C, RO_002BD820, RO_002BD824;

extern QW D_002BD830, D_002BD840;

extern "C" void CPLCY_Destruct(CPLCY *);

extern "C" void CPLCY_Destruct_thunk(CPLCY *);

extern "C" void ResetFollowCameraController(CPLCY *);

extern "C" void SetCmLookAt(CM *, QW, QW, float, float);

void SetResetFlag(CM *);

void SetCmPolicy(CM *, CPP, CPLCY *, SO *, void *);

static inline void SetSmpa(SMPA *psmpa, float g0, float g8, float gC)
{
    psmpa->field_0x0 = g0;
    psmpa->field_0xC = gC;
    psmpa->field_0x8 = g8;
    psmpa->field_0x4 = 0;
}

extern "C" void InitCm(CM *pcm)
{
    if (B_002DDF34 == 0) {
        B_002DDF34 = 1;
        B_002DDF30 = 0x80303030;
    }
    SMPA *psmpa = &pcm->smpaFov;
    MATRIX4 *pmat = &pcm->mat;
    pcm->sNearFog = RO_002BD81C;
    pcm->rMrd = 1.0f;
    pcm->rMrdRatio = 1.0f;
    pcm->sFarFog = RO_002BD820;
    pcm->radFovTarget = 1.0f;
    pcm->uFogMax = RO_002BD824;
    #ifdef VERSION_EU
    pcm->rAspect = SCREEN_WIDTH / SCREEN_HEIGHT;
#else
    pcm->rAspect = 1.2987015f;
#endif
    pcm->sNearClip = 100.0f;
    pcm->sFarClip = 100000.0f;
    pcm->radFov = 1.0f;
    pcm->rgbaFog = *(RGBA *)&B_002DDF30;
    SetSmpa(psmpa, 0.5f, 0.1f, 10.0f);
    memset(pmat, 0, 0x40);
    pmat->mat[3][3] = 1.0f;
    pmat->mat[2][2] = 1.0f;
    pmat->mat[1][1] = 1.0f;
    pcm->mat.mat[0][0] = 1.0f;
    RecalcCmFrustrum(pcm);
    SetCmLookAt(pcm, D_002BD830, D_002BD840, 0.0f, 0.0f);
    SetResetFlag(pcm);
    pcm->ccpr = 0;
    CPLCY_Destruct_thunk(&pcm->cpman);
    ResetFollowCameraController(&pcm->cptn);
    CPLCY_Destruct(&pcm->cplook);
    CPLCY_Destruct(&pcm->cplcyCamobj);
    CPLCY_Destruct(&pcm->cpclose);
    CPLCY_Destruct(&pcm->cppolicy);
    CPLCY_Destruct(&pcm->k30cam);
    CPLCY_Destruct(&pcm->cpattach);
    pcm->pregion = 0;
    pcm->field_0x14 = 0xFF;
    SetCmPolicy(pcm, CPP_BASE, &pcm->cpman, 0, 0);
    pcm->nJolt = -1;
    pcm->tJolt = -10.0f;
}

/* marks the camera as cut, keeping a higher mark */
void SetResetFlag(CM *pcm)
{
    int fCut = pcm->fCut;
    int fCutMin = 1;
    if (fCut > fCutMin)
        fCutMin = fCut;
    pcm->fCut = fCutMin;
}

extern "C" void bevy_camera_cm_14d8d8(CM *pcm, float arg0, float arg1)
{
    int fCut = pcm->fCut;
    pcm->field_0x308 = arg1;
    pcm->field_0x304 = arg0;
    int fCutMin = 2;
    if (fCut > fCutMin)
        fCutMin = fCut;
    pcm->fCut = fCutMin;
}

extern "C" MATRIX4 InvertMatrix4Affine(const MATRIX4 *);

extern "C" MATRIX4 c14D8F8__ml__FRC7MATRIX4T0(const MATRIX4 &, const MATRIX4 &);

/* out = proj * the inverse of the view basis, whose axes are the eye matrix's -row 1, -row 2 and row 0 at its position */
extern "C" void CombineEyeLookAtProj(const MATRIX4 *eye, const MATRIX4 *proj, MATRIX4 *out)
{
    MATRIX4 basis;
    memset(&basis, 0, sizeof(basis));
    basis.mat[3][3] = 1.0f;
    basis.mat[2][2] = 1.0f;
    basis.mat[1][1] = 1.0f;
    basis.mat[0][0] = 1.0f;
    for (int column = 0; column < 3; column++) {
        basis.mat[0][column] = -eye->mat[1][column];
        basis.mat[1][column] = -eye->mat[2][column];
        basis.mat[2][column] = eye->mat[0][column];
        basis.mat[3][column] = eye->mat[3][column];
    }
    *out = c14D8F8__ml__FRC7MATRIX4T0(*proj, InvertMatrix4Affine(&basis));
}

static inline QW UnitDirection(QW direction)
{
    return ScaleByReciprocalX(direction, SqrtX(DotProduct(direction, direction)));
}

extern "C" void BuildFrustrum(float x, float y, const MATRIX3Q *basis, VECTOR *planes)
{
    VectorHolder sx = VectorHolderFromFloat(x);
    QW right = UnitDirection(ScaleAddX(basis->row[0], basis->row[1], sx.m_q));
    *(QW *)&planes[0] = CrossProduct(basis->row[2], right);
    VectorHolder nx = VectorHolderFromFloat(-x);
    QW left = UnitDirection(ScaleAddX(basis->row[0], basis->row[1], nx.m_q));
    *(QW *)&planes[1] = CrossProduct(left, basis->row[2]);
    VectorHolder sy = VectorHolderFromFloat(y);
    QW top = UnitDirection(ScaleAddX(basis->row[0], basis->row[2], sy.m_q));
    *(QW *)&planes[2] = CrossProduct(top, basis->row[1]);
    VectorHolder ny = VectorHolderFromFloat(-y);
    QW bottom = UnitDirection(ScaleAddX(basis->row[0], basis->row[2], ny.m_q));
    *(QW *)&planes[3] = CrossProduct(basis->row[1], bottom);
}

#ifdef __mips__
static inline float GMax(float a, float b) { return a >? b; }
#else
static inline float GMax(float a, float b) { return a > b ? a : b; } /* host: clang has no >? */
#endif

extern "C" float tanf(float);

void BuildSimpleProjectionMatrix(float, float, float, float, float, float, MATRIX4 *);

void BuildCmFgfn(CM *, float, FGFN *);

void UpdateCmMat4(CM *);

void RecalcCmFrustrum(CM *pcm)
{
    float yScreenRange = tanf(pcm->radFov * 0.5f);
    pcm->yScreenRange = yScreenRange;
    float xScreenRange = yScreenRange * pcm->rAspect;
    pcm->xScreenRange = xScreenRange;
    float rMrd = pcm->rMrdRatio * (1.0f / pcm->radFov);
    pcm->rMrd = GMax(1.0f, rMrd);
    pcm->sRadiusNearClip = yScreenRange * Sqrt(pcm->rAspect * pcm->rAspect + 1.0f) * pcm->sNearClip + 1.0f;
    BuildSimpleProjectionMatrix(512.0f / (xScreenRange * 4096.0f), GS_FIELD_HEIGHT / (yScreenRange * 4096.0f), 0.0f, 0.0f,
        pcm->sNearClip, pcm->sFarClip, &pcm->matProj);
    BuildCmFgfn(pcm, 1.0f, &pcm->fgfn);
    UpdateCmMat4(pcm);
}

extern "C" float D_002BD850;

extern "C" float D_002BD854;

extern "C" CLQ D_002BD860;

extern "C" QW D_002BD870;

extern "C" QW D_002BD880;

extern "C" QW D_002BD890;

extern "C" QW D_002BD8A0;

extern "C" QW D_002A2DE0;

extern "C" LM g_2bbb60;

extern "C" float sinf(float);

extern "C" MATRIX3Q LoadRotateMatrix(QW);

extern "C" void *__as__6VECTORG9VU_VECTOR(void *, QW);

extern "C" MATRIX4 __ml__FRC7MATRIX4T0(const MATRIX4 &, const MATRIX4 &);

extern "C" void CombineEyeLookAtProj(const MATRIX4 *eye, const MATRIX4 *proj, MATRIX4 *out);

extern "C" void BuildFrustrum(float x, float y, const MATRIX3Q *basis, VECTOR *planes);

extern "C" void func_0014E078(CM *);

void FInvertMatrix4(MATRIX4 *, MATRIX4 *);

static inline float GEvaluateClq(CLQ *pclq, float g)
{
    return pclq->g0 + g * (pclq->g1 + g * pclq->g2);
}

static inline float GLimitLm(LM *plm, float g)
{
    float lo = plm->gMin;
    float hi = plm->gMax;
    if (g < lo)
        return lo;
    if (hi < g)
        return hi;
    return g;
}

static inline void BuildMatrix4(MATRIX4 *pmat, const MATRIX3Q *pmatRot, QW pos)
{
    __as__6VECTORG9VU_VECTOR(&pmat->row[3], pos);
    pmat->row[0] = pmatRot->row[0];
    pmat->row[1] = pmatRot->row[1];
    pmat->row[2] = pmatRot->row[2];
    pmat->mat[2][3] = 0.0f;
    pmat->mat[1][3] = 0.0f;
    pmat->mat[0][3] = 0.0f;
    pmat->mat[3][3] = 1.0f;
}

/* the wide frustrum's factors over the screen's width and height */
#define FRUSTRUM_WIDE_SCALE_X 7.93f
#ifdef VERSION_EU
#define FRUSTRUM_WIDE_SCALE_Y 15.8f
#else
#define FRUSTRUM_WIDE_SCALE_Y 18.1f
#endif

void UpdateCmMat4(CM *pcm)
{
    float dt = g_2dded0.t - pcm->tJolt;
    if (D_002BD850 < dt) {
        CombineEyeLookAtProj(&pcm->mat, &pcm->matProj, &pcm->matClip);
    } else {
        float gEnvelope = GLimitLm(&g_2bbb60, GEvaluateClq(&D_002BD860, dt / D_002BD850));
        QW shake = QuadFromFloat(sinf(dt * D_002BD854) * gEnvelope);
        MATRIX4 mat;
        {
            MATRIX3Q matRot = LoadRotateMatrix(VectorScaleX(D_002BD880, VU_VALUE(shake).m_q));
            BuildMatrix4(&mat, &matRot, VectorScaleX(D_002BD870, VU_VALUE(shake).m_q));
        }
        mat = __ml__FRC7MATRIX4T0(pcm->mat, mat);
        VECTOR vecScale;
        VECTOR vecCenter;
        *(QW *)&vecScale = ScaleAddX(D_002A2DE0, D_002BD890, VU_VALUE(shake).m_q);
        *(QW *)&vecCenter = VectorScaleX(D_002BD8A0, VU_VALUE(shake).m_q);
        MATRIX4 matProj;
        BuildSimpleProjectionMatrix(vecScale.x * 512.0f / (pcm->xScreenRange * 4096.0f), vecScale.y * GS_FIELD_HEIGHT / (pcm->yScreenRange * 4096.0f),
                                    vecCenter.x, vecCenter.y, pcm->sNearClip, pcm->sFarClip, &matProj);
        CombineEyeLookAtProj(&mat, &matProj, &pcm->matClip);
    }
    FInvertMatrix4(&pcm->matClip, &pcm->matClipToWorld);
    int i;
    BuildFrustrum(pcm->xScreenRange, pcm->yScreenRange, (MATRIX3Q *)&pcm->mat, pcm->anormalFrustrum);
    {
        const float *pg3 = &pcm->anormalFrustrum[3].x;
        VECTOR *protated = pcm->anormalFrustrumTranspose;
        const float *pg2 = &pcm->anormalFrustrum[2].x;
        const float *pg1 = &pcm->anormalFrustrum[1].x;
        const float *pg0 = &pcm->anormalFrustrum[0].x;
        for (i = 0; i < 3; i++) {
            protated->x = *pg0++;
            protated->y = *pg1++;
            protated->z = *pg2++;
            protated->w = *pg3++;
            protated++;
        }
    }
    BuildFrustrum(pcm->xScreenRange * FRUSTRUM_WIDE_SCALE_X, pcm->yScreenRange * FRUSTRUM_WIDE_SCALE_Y, (MATRIX3Q *)&pcm->mat, pcm->anormalFrustrumWide);
    {
        const float *pg0 = &pcm->anormalFrustrumWide[0].x;
        const float *pg1 = &pcm->anormalFrustrumWide[1].x;
        const float *pg2 = &pcm->anormalFrustrumWide[2].x;
        const float *pg3 = &pcm->anormalFrustrumWide[3].x;
        for (i = 0; i < 3; i++) {
            VECTOR *protated = &pcm->anormalFrustrumWideTranspose[i];
            protated->x = pg0[i];
            protated->y = pg1[i];
            protated->z = pg2[i];
            protated->w = pg3[i];
        }
    }
    func_0014E078(pcm);
}

/* orders zones for the camera: by state and then field_0xE4, larger first; then by tState, earlier first; then by address */
extern "C" int func_0014E000(BSPZONE **ppregionFirst, BSPZONE **ppregionSecond)
{
    BSPZONE *pregionFirst = *ppregionFirst;
    BSPZONE *pregionSecond = *ppregionSecond;
    int diff = pregionSecond->state - pregionFirst->state;
    if (diff != 0)
        return diff;
    diff = pregionSecond->field_0xE4 - pregionFirst->field_0xE4;
    if (diff != 0)
        return diff;
    if (pregionFirst->tState < pregionSecond->tState)
        return -1;
    if (pregionSecond->tState < pregionFirst->tState)
        return 1;
    return (int)(pregionFirst - pregionSecond);
}

extern "C" int CploFindSwObjectsByClass(SW *, unsigned, int, void *, int, BSPZONE **);

extern "C" void func_002273F0(BSPZONE *, QW);

extern "C" void qsort(void *, int, int, int (*)(const void *, const void *));

extern "C" void bevy_camera_cm_14e148(CM *, BSPZONE *);

/* follows the first of the zones around the camera, when the camera is inside it */
extern "C" void func_0014E078(CM *pcm)
{
    BSPZONE *apregion[0x20];
    QW posCm = pcm->mat.row[3];
    int cpregion = CploFindSwObjectsByClass(&B_003DD490, CID_BSPZONE, 5, 0, 0x20, apregion);
    for (int ipregion = 0; ipregion < cpregion; ipregion++)
        func_002273F0(apregion[ipregion], posCm);
    qsort(apregion, cpregion, 4, (int (*)(const void *, const void *))func_0014E000);
    if (cpregion > 0 && apregion[0]->state == 1)
        bevy_camera_cm_14e148(pcm, apregion[0]);
}

extern "C" void bevy_camera_cm_14e148(CM *pcm, BSPZONE *pregion)
{
    if (pregion != pcm->pregion) {
        pcm->pregion = pregion;
        pcm->field_0x14 = pregion->grf;
    }
}

extern "C" void SetCmPosMat(CM *pcm, MATRIX4 *pmat)
{
    pcm->mat.row[0] = pmat->row[0];
    pcm->mat.row[1] = pmat->row[1];
    pcm->mat.row[2] = pmat->row[2];
    pcm->mat.row[3] = pmat->row[3];
    UpdateCmMat4(pcm);
}

extern "C" void ConvertOffsetToSpherical(QW, float *, float *, int);

extern "C" MATRIX3Q LoadRotateMatrixPanTilt(float, float);

/* Puts the camera at posEye, turned towards posTarget and then by dradPan and dradTilt */
extern "C" void SetCmLookAt(CM *pcm, QW posEye, QW posTarget, float dradPan, float dradTilt)
{
    float radPan;
    float radTilt;
    ConvertOffsetToSpherical(VectorSub(posTarget, posEye), &radPan, &radTilt, 0);
    MATRIX3Q matRot = LoadRotateMatrixPanTilt(radPan + dradPan, radTilt + dradTilt);
    BuildMatrix4(&pcm->mat, &matRot, posEye);
    UpdateCmMat4(pcm);
}

void FitRecipFunction(float, float, float, float, float *, float *);

void BuildCmFgfn(CM *pcm, float scale, FGFN *pfgfn)
{
    if (scale == 3.402823466e+38f)
        scale = 1.0f;
    FitRecipFunction(1.0f, 4080.0f, pcm->sFarFog / pcm->sNearFog, (1.0f - pcm->uFogMax * scale) * 4080.0f, &pfgfn->duFogBias,
        &pfgfn->ruFog);
    float duFogBias = pfgfn->duFogBias + 8417280.0f;
    pfgfn->duFogBias = duFogBias;
    pfgfn->sNearFog = pcm->sNearFog;
    pfgfn->duFogPlusClipBias = duFogBias + 8192.0f;
}

INCLUDE_ASM(0X14E320);

extern "C" void *memmove(void *, const void *, unsigned int);

void SetCmPolicy(CM *pcm, CPP cpp, CPLCY *pcplcy, SO *psoFocus, void *pv)
{
    if ((unsigned)pcm->ccpr > 7)
        return;
    int icpr;
    for (icpr = 0; icpr < pcm->ccpr; icpr++)
        if (pcm->acpr[icpr].cpp < cpp)
            break;
    /* moves the records from icpr up by one; CM::acpr starts 0x31 records into CM */
    CPR *pcprNext = (CPR *)(icpr * sizeof(CPR) + (unsigned int)pcm);
    pcprNext += 0x32;
    memmove(pcprNext, (CPR *)(icpr * sizeof(CPR) + (unsigned int)pcm) + 0x31, (pcm->ccpr - icpr) * sizeof(CPR));
    pcm->acpr[icpr].cpp = cpp;
    pcm->acpr[icpr].pcplcy = pcplcy;
    pcm->acpr[icpr].psoFocus = psoFocus;
    pcm->acpr[icpr].pv = pv;
    pcm->ccpr += 1;
    pcplcy->Set(pv);
    if (icpr == 0) {
        if (pcm->ccpr > 1)
            pcm->acpr[1].pcplcy->Deactivate(pcm->acpr[1].psoFocus, pcm->acpr[1].pv);
        pcm->tActivateCplcy = g_2dded0.t;
        pcplcy->Activate(psoFocus, pv);
    }
}

void RevokeCmPolicy(CM *pcm, int grf, CPP cpp, CPLCY *pcplcy, SO *pso, void *pv)
{
    CPR *pcprOut = pcm->acpr;
    SO *psoFirst = 0;
    CPLCY *pcplcyFirst = 0;
    void *pvFirst = 0;
    int icpr = 0;
    CPR *pcpr = pcm->acpr;
    for (; icpr < pcm->ccpr; icpr++, pcpr++) {
        if ((!(grf & 1) || cpp == pcpr->cpp) && ((grf & 2) == 0 || pcplcy == pcpr->pcplcy) &&
            ((grf & 4) == 0 || pso == pcpr->psoFocus) && ((grf & 8) == 0 || pv == pcpr->pv)) {
            if (icpr == 0) {
                pcplcyFirst = pcpr->pcplcy;
                psoFirst = pcpr->psoFocus;
                pvFirst = pcpr->pv;
            }
            pcpr->pcplcy->Revoke(pcpr->pv);
        } else {
            *pcprOut++ = *pcpr;
        }
    }
    pcm->ccpr = (int)(pcprOut - pcm->acpr);
    if (pcplcyFirst != 0) {
        pcplcyFirst->Deactivate(psoFirst, pvFirst);
        if (pcm->ccpr > 0) {
            pcm->tActivateCplcy = g_2dded0.t;
            pcm->acpr[0].pcplcy->Activate(pcm->acpr[0].psoFocus, pcm->acpr[0].pv);
        }
    }
}

extern "C" VECTOR *ComputePolarOffset_14E698(VECTOR *, float, float, float);

extern "C" VECTOR *CalcCmAdjust__FP2CMP2SOP6CPDEFIP6VECTOR(VECTOR *result, CPDEFI *pcpdefi)
{
    return ComputePolarOffset_14E698(result, pcpdefi->radHome + 3.1415927f, pcpdefi->sAdjust, 0.0f);
}

static inline void ClearXyz(VECTOR *pv)
{
    pv->z = 0.0f;
    pv->y = 0.0f;
    pv->x = 0.0f;
}

/* the last frame's length in lane x of a holder */
// steer-ok: dt is read through a pointer to the clock
static inline VectorHolder FrameTimeHolder(const CLOCK *pclock)
{
    return VectorHolderFromMemory(pclock->dt);
}

/* a damped spring that moves *ppos, at velocity *pvel, towards target; a camera cut puts it there at rest */
extern "C" void SpringCm__FfffP2CMP6VECTORP6VECTORP6VECTOR(CM *pcm, QW *ppos, VECTOR *pvel, QW target, float spring, float damping)
{
    if (pcm->fCut != 0) {
        *ppos = target;
        ClearXyz(pvel);
        return;
    }
    QW accel = BlendX(VectorHolderFromFloat(spring).m_q, VectorSub(target, *ppos), VectorHolderFromFloat(damping).m_q, *(QW *)pvel);
    *(QW *)pvel = ScaleAddX(*(QW *)pvel, accel, FrameTimeHolder(&g_2dded0).m_q);
    *ppos = ScaleAddX(*ppos, *(QW *)pvel, FrameTimeHolder(&g_2dded0).m_q);
}

extern "C" QW CalcCmAdjust__FP2CMP2SOP6CPDEFIP6VECTOR_14E768(CM *, CPDEFI *);

extern "C" int FIsBasicDerivedFrom(SO *, int);

extern "C" void SpringCm__FfffP2CMP6VECTORP6VECTORP6VECTOR_14E768(CM *, QW *, VECTOR *, QW, float, float);

extern "C" QW g_2a2dd0;

extern "C" void AdjustCmCpdefi__FP2CMP2SOfP6CPDEFI(CM *pcm, SO *pso, float, CPDEFI *pcpdefi)
{
    QW adjust = CalcCmAdjust__FP2CMP2SOP6CPDEFIP6VECTOR_14E768(pcm, pcpdefi);
    if (FIsBasicDerivedFrom(pso, 0x34)) {
        switch (((JT *)pso)->attachMode) {
        case 0:
            SpringCm__FfffP2CMP6VECTORP6VECTORP6VECTOR_14E768(pcm, &pcm->dposAdjust, &pcm->vAdjust, adjust, 5.0f, -3.5f);
            SpringCm__FfffP2CMP6VECTORP6VECTORP6VECTOR_14E768(pcm, &pcm->field_0x2E0, &pcm->field_0x2F0, g_2a2dd0, 5.0f, -3.5f);
            break;
        case 1:
            SpringCm__FfffP2CMP6VECTORP6VECTORP6VECTOR_14E768(pcm, &pcm->dposAdjust, &pcm->vAdjust, adjust, 1.0f, -10.0f);
            SpringCm__FfffP2CMP6VECTORP6VECTORP6VECTOR_14E768(pcm, &pcm->field_0x2E0, &pcm->field_0x2F0, pcm->field_0x2E0, 0.0f, -10.0f);
            break;
        case 2:
            SpringCm__FfffP2CMP6VECTORP6VECTORP6VECTOR_14E768(pcm, &pcm->dposAdjust, &pcm->vAdjust, adjust, 5.0f, -3.5f);
            break;
        }
    } else {
        SpringCm__FfffP2CMP6VECTORP6VECTORP6VECTOR_14E768(pcm, &pcm->dposAdjust, &pcm->vAdjust, adjust, 5.0f, -3.5f);
        SpringCm__FfffP2CMP6VECTORP6VECTORP6VECTOR_14E768(pcm, &pcm->field_0x2E0, &pcm->field_0x2F0, g_2a2dd0, 5.0f, -3.5f);
    }
    pcpdefi->posAdjust = VectorAdd(pcpdefi->pos, pcm->dposAdjust);
}

extern "C" QW CalcCmAdjust__FP2CMP2SOP6CPDEFIP6VECTOR_14E920();

extern "C" void ResetCmAdjust__FP2CMP2SOP6CPDEFI(CM *pcm)
{
    pcm->dposAdjust = CalcCmAdjust__FP2CMP2SOP6CPDEFIP6VECTOR_14E920();
    ClearXyz(&pcm->vAdjust);
    ClearXyz(&pcm->field_0x2F0);
}

extern "C" QW CalcCmAdjust__FP2CMP2SOP6CPDEFIP6VECTOR_14E968(CM *pcm, CPDEFI *pcpdefi);

/* Sly 1's name keeps a float dt; ActivateCptn (its only caller) sets no $f12, and no override of SO slot 50 reads one. */
extern "C" void GetCmCpdefi__FP2CMP2SOfP6CPDEFI(CM *pcm, SO *pso, CPDEFI *pcpdefi)
{
    if (pso == pcm->psoCpdefi) {
        *pcpdefi = pcm->cpdefi;
    } else {
        pso->GetCpdefi(pcpdefi);
        QW adjust = CalcCmAdjust__FP2CMP2SOP6CPDEFIP6VECTOR_14E968(pcm, pcpdefi);
        pcpdefi->posAdjust = VectorAdd(pcpdefi->pos, adjust);
    }
}

/* The objects the camera collides with, as these functions read them: a BSP, its node count at 0x70 and its nodes at 0x74. Their class
   is not known (so.h's SO has another field at 0x70). */
struct BSPHOLDER {
    u8 unknown_0x0[0x70];
    /* 0x70 */ s32 cbsp;
    /* 0x74 */ BSP *absp;
};
extern "C" {
int ClsgClipEdgeToBsp(BSP *pbsp, BSP *pbspLast, QW from, QW to, int clsgMax, LSG *alsg);
int ClsgMergeAlsg(int clsg, LSG *alsg, int clsgOther, LSG *alsgOther, int clsgMax, LSG *alsgOut, int flag);
}
/* finds the first stretch of the segment longer than duMin (as a fraction of it) that none of the objects' BSPs covers */
extern "C" int FFindCmClearInterval(float duMin, int cpso, BSPHOLDER **apso, QW posFrom, QW posTo, float *puFrom, float *puTo)
{
    LSG alsg[0x40];
    int clsg = 0;
    for (int ipso = 0; ipso < cpso; ipso++) {
        BSPHOLDER *pso = apso[ipso];
        BSP *absp = pso->absp;
        int clsgNew = ClsgClipEdgeToBsp(absp, absp + pso->cbsp, posFrom, posTo, 0x40 - clsg, &alsg[clsg]);
        if (clsgNew)
            clsg = ClsgMergeAlsg(clsg, alsg, clsgNew, &alsg[clsg], 0x40, alsg, 0);
    }
    int ilsg;
    float uFrom;
    float uTo;
    for (ilsg = 0; ilsg <= clsg; ilsg++) {
        uFrom = ilsg > 0 ? alsg[ilsg - 1].as[1] : 0.0f;
        uTo = ilsg < clsg ? alsg[ilsg].as[0] : 1.0f;
        if (duMin < uTo - uFrom)
            break;
    }
    if (ilsg > clsg)
        return 0;
    if (puFrom)
        *puFrom = uFrom;
    if (puTo)
        *puTo = uTo;
    return 1;
}

extern "C" int FFindCmClearInterval(float duMin, int cpso, BSPHOLDER **apso, QW posFrom, QW posTo, float *puFrom, float *puTo);

extern "C" QW ComputeDirectionFromAngles(float radPan, float radTilt, float sRadius);

extern "C" int D_002BD8B0[];

/* tries directions around pos, out to sRadius, and returns the position at the nearest start of a clear stretch */
extern "C" QW FindCmClosestClearPos(int cpso, BSPHOLDER **apso, QW pos, float sRadius)
{
    float du = 5.0f / sRadius;
    float uBest = 3.402823466e+38f;
    QW posBest = pos;

    for (int iring = 0; iring < 9; iring++) {
        int cpoint = D_002BD8B0[iring];
        float radTilt = (float)(iring - 4) * 0.3926991f;

        for (int ipoint = 0; ipoint < cpoint; ipoint++) {
            float uFrom;
            float uTo;
            QW offset = ComputeDirectionFromAngles((float)ipoint * 3.1415927f / (float)cpoint, radTilt, 1.0f);
            QW posTo = ScaleAddX(pos, offset, VectorHolderFromFloat(sRadius).m_q);

            if (FFindCmClearInterval(2.0f * du, cpso, apso, pos, posTo, &uFrom, &uTo)) {
                if (uFrom > 0.0f) {
                    uFrom += du;
                }
                if (uFrom < uBest) {
                    uBest = uFrom;
                    posBest = BlendThreeX(VectorHolderFromFloat(1.0f - uBest).m_q, pos, VectorHolderFromFloat(uBest).m_q, posTo,
                                          VectorHolderFromFloat(-1.0f).m_q, offset);
                }
            }
        }
    }
    return posBest;
}

typedef float (*PFNSQUISH)(void *, QW, QW, SBI *);

extern "C" void *AllocateBackMemory(ALLOCREQ *);

extern "C" int CsbiIntersectSphereBsp__FP6VECTORfiP3BSPT3P4GEOMiP3SBI(QW, float, GEOM *, BSP *, int, void *, int, SBI *);

extern "C" void SolveInequalities(int, const float *, const float *, float *, float);

extern float D_FLT_002BD8D4;

static inline void *PvAllocStack(int cb)
{
    ALLOCREQ req;
    req.cb = cb;
    req.cbAlign = 0x10;
    return AllocateBackMemory(&req);
}

/* sum + step * scale */
static inline QW AddScaled(QW sum, const QW &step, float scale)
{
    QW quadScale = VectorHolderFromFloat(scale).m_q;
    return ScaleAddX(sum, step, quadScale);
}

/* the move `vec` of the camera eye at `pos`, corrected so that its sphere stays out of the shapes it touches: one inequality per contact, whose
   right-hand side pfnsquish gives, and the correction along the contact normals is at most sLimit long */
extern "C" QW SquishCmEye(void *pvContext, int cpgeom, GEOM **apgeom, PFNSQUISH pfnsquish, QW pos, QW vec, float radius, float sLimit)
{
    SBI asbi[0x40];
    QW vecSquished = vec;
    int csbi = 0;
    for (int ipgeom = 0; ipgeom < cpgeom; ipgeom++) {
        GEOM *pgeom = apgeom[ipgeom];
        csbi += CsbiIntersectSphereBsp__FP6VECTORfiP3BSPT3P4GEOMiP3SBI(pos, radius, pgeom, &pgeom->bsp.absp[pgeom->bsp.cbspBound], 0, 0, 0x40 - csbi, &asbi[csbi]);
    }
    if (csbi == 0)
        return vecSquished;
    {
        CStackFrame frame;
        QW zero = VectorZero();
        float *aag = (float *)PvAllocStack(csbi * csbi * 4);
        float *ag = (float *)PvAllocStack(csbi * 4);
        float *agSoln = (float *)PvAllocStack(csbi * 4);
        float *pg = aag;
        int isbi;
        for (isbi = 0; isbi < csbi; isbi++) {
            for (int isbiOther = 0; isbiOther < csbi; isbiOther++) {
                StoreLaneXWord(pg, DotProductByReference(asbi[isbi].normal, asbi[isbiOther].normal));
                pg++;
            }
        }
        pg = ag;
        for (isbi = 0; isbi < csbi; isbi++)
            *pg++ = pfnsquish(pvContext, pos, vec, &asbi[isbi]);
        SolveInequalities(csbi, aag, ag, agSoln, D_FLT_002BD8D4 * sLimit);
        pg = agSoln;
        QW sum = zero;
        for (isbi = 0; isbi < csbi; isbi++)
            sum = AddScaled(sum, asbi[isbi].normal, *pg++);
        vecSquished = VectorAdd(vec, ClampVectorLength(sum, sLimit));
    }
    return vecSquished;
}

/* the camera collides with an object only if it has a BSP */

extern "C" int func_0014F030(void* unused, BSPHOLDER* holder)
{
    return holder->cbsp > 0;
}

struct SMP;

extern SMP D_002BD8E0;

extern float D_FLT_002BD8D8;

extern float B_FLT_002DDEE0;

extern "C" float GSmooth__FfffP3SMPPf(float, float, float, SMP *, float *);

/* the right-hand side of a contact's inequality in SquishCmEye: plane is an SBI, its position and normal. The rate GSmooth returns for
   the contact's distance, with the near clip sphere's radius less D_FLT_002BD8D8 as its target, against the eye's move along the
   normal */
extern "C" float SvSquishCmEyeConstraint(CM *pcm, void *unused, QW point, QW *plane)
{
    float dg;
    GSmooth__FfffP3SMPPf(LaneXMoved(PlaneDistance(plane[1], plane[0])), pcm->sRadiusNearClip - D_FLT_002BD8D8, B_FLT_002DDEE0, &D_002BD8E0, &dg);
    const QW &eye = point;
    return LaneXMoved(DotProduct(eye, plane[1])) - dg;
}

extern "C" QW D_002BD8F0;

extern "C" QW D_002BD900;

extern "C" float D_FLT_002BD8D8;

extern "C" float D_FLT_002BD8DC;

extern "C" void bevy_camera_follow_push_out(SW *, QW, QW, void *, void *, int *, SO ***);

extern "C" int func_0014F030_14F110(void *, BSPHOLDER *);

extern "C" float SvSquishCmEyeConstraint_14F110(void *, void *, QW, QW *);

extern "C" QW SquishCmEye_14F110(CM *, int, SO **, float (*)(void *, void *, QW, QW *), float, float, QW, QW);

/* the velocity that covers `move` in one camera step */
static inline QW VelocityFromMove(QW move, const CLOCK &clock)
{
    return ScaleByReciprocalX(move, VectorHolderFromMemory(clock.field_0x10).m_q);
}

/* where `velocity` takes `pos` in one camera step */
static inline QW StepPosition(QW pos, QW velocity, const CLOCK &clock)
{
    return ScaleAddX(pos, velocity, VectorHolderFromMemory(clock.field_0x10).m_q);
}

/* The camera eye for this frame: the move from pos to posNext as a velocity, squished by the objects around pos, then stepped from pos. */
extern "C" QW ClipCmEye(CM *pcm, QW pos, QW posNext)
{
    QW velocity = VelocityFromMove(VectorSub(posNext, pos), g_2dded0);
    QW posMin = VectorAdd(pos, D_002BD8F0);
    QW posMax = VectorAdd(pos, D_002BD900);
    CStackFrame frame;
    int cpso;
    SO **apso;
    bevy_camera_follow_push_out(&B_003DD490, posMin, posMax, (void *)func_0014F030_14F110, 0, &cpso, &apso);
    float speed = LaneX(SqrtX(DotProduct(velocity, velocity)));
    velocity = SquishCmEye_14F110(pcm, cpso, apso, SvSquishCmEyeConstraint_14F110, D_FLT_002BD8D8, speed + D_FLT_002BD8DC, pos, velocity);
    return StepPosition(pos, velocity, g_2dded0);
}

INCLUDE_ASM(0X14F268);

/* the screen point of a world position: x the depth, y horizontal and z vertical, divided by the depth when it is in front of the camera */
extern "C" QW ConvertCmWorldToScreen(CM *camera, QW position)
{
    VECTORQUAD view;
    MATRIX4 matView = InvertMatrix4Affine(&camera->mat);
    view.q = TransformPoint(position, matView.row[0], matView.row[1], matView.row[2], matView.row[3]);
    float depth = view.v.x;
    float horizontal = -view.v.y / camera->xScreenRange;
    float vertical = view.v.z / camera->yScreenRange;
    view.v.z = depth;
    view.v.y = vertical;
    view.v.x = horizontal;
    if (depth > 0.0001f) {
        view.v.x = horizontal / depth;
        view.v.y = vertical / depth;
    }
    return view.q;
}

INCLUDE_ASM(0X14F3C0);

extern "C" void *c14F3C8__as__6VECTORG9VU_VECTOR(void *, QW);

/* moves the camera to pos */
extern "C" void func_0014F3C8(CM *pcm, QW pos)
{
    MATRIX4 mat;
    mat.row[0] = pcm->mat.row[0];
    mat.row[1] = pcm->mat.row[1];
    mat.row[2] = pcm->mat.row[2];
    mat.row[3] = pcm->mat.row[3];
    c14F3C8__as__6VECTORG9VU_VECTOR(&mat.row[3], pos);
    mat.mat[3][3] = 1.0f;
    SetCmPosMat(pcm, &mat);
}

/* turns the camera as pmat, keeping its position */
extern "C" void SetCmMat(CM *pcm, MATRIX4 *pmat)
{
    MATRIX4 mat;

    mat.row[0] = pmat->row[0];
    mat.row[1] = pmat->row[1];
    mat.row[2] = pmat->row[2];
    mat.row[3] = pcm->mat.row[3];
    mat.mat[2][3] = 0.0f;
    mat.mat[1][3] = 0.0f;
    mat.mat[0][3] = 0.0f;
    SetCmPosMat(pcm, &mat);
}

extern "C" QW DecomposeRotateMatrixEuler(QW *);

/* the camera's rotation as Euler angles in degrees */
extern "C" QW bevy_camera_cm_14f478(CM *pcm)
{
    QW euler = DecomposeRotateMatrixEuler((QW *)&pcm->mat);
    return VectorHolderFromFloats3(LaneX(euler) * DEGREES_PER_RADIAN, LaneYInGeneralRegister(euler) * DEGREES_PER_RADIAN, LaneZInGeneralRegister(euler) * DEGREES_PER_RADIAN).m_q;
}

extern "C" void LoadRotateMatrixEuler__FP6VECTORP7MATRIX3_14F4E0(MATRIX3Q *, QW);

/* turns the camera to Euler angles in degrees, keeping its position */
extern "C" void func_0014F4E0(CM *pcm, QW vecDegrees)
{
    struct LOCALS { MATRIX4 matrix; QW euler; MATRIX3Q rotate; } l;
    float x = LaneX(vecDegrees) * RADIANS_PER_DEGREE;
    float y = LaneYInGeneralRegister(vecDegrees) * RADIANS_PER_DEGREE;
    float z = LaneZInGeneralRegister(vecDegrees) * RADIANS_PER_DEGREE;
    l.matrix.row[0] = pcm->mat.row[0];
    l.matrix.row[1] = pcm->mat.row[1];
    l.matrix.row[2] = pcm->mat.row[2];
    l.matrix.row[3] = pcm->mat.row[3];
    l.euler = VectorFromFloats3(x, y, z);
    LoadRotateMatrixEuler__FP6VECTORP7MATRIX3_14F4E0(&l.rotate, l.euler);
    l.matrix.row[0] = l.rotate.row[0];
    l.matrix.row[1] = l.rotate.row[1];
    l.matrix.row[2] = l.rotate.row[2];
    l.matrix.mat[2][3] = 0.0f;
    l.matrix.mat[1][3] = 0.0f;
    l.matrix.mat[0][3] = 0.0f;
    SetCmPosMat(pcm, &l.matrix);
}

extern "C" void SetCmFov(CM *pcm, f32 radFov)
{
    int fChanged = __builtin_fabsf(radFov - pcm->radFov) > 0.0001f;
    pcm->radFov = radFov;
    pcm->radFovTarget = radFov;
    pcm->dradFov = 0.0f;
    if (fChanged != 0) {
        RecalcCmFrustrum(pcm);
    }
}

void func_0014F5F8(CM *pcm, f32 radFovTarget)
{
    CPLCY *pcplcy = pcm->acpr[0].pcplcy;
    pcm->radFovTarget = radFovTarget;
    if (pcplcy != 0) {
        pcplcy->savedRadFovTarget = radFovTarget;
    }
}

extern "C" void SetCmNearClip(CM *pcm, f32 sNearClip)
{
    pcm->sNearClip = sNearClip;
    RecalcCmFrustrum(pcm);
}

/* sets the near clip, and saves it in the current policy */
void bevy_camera_cm_14f630(CM *pcm, float sNearClip)
{
    SetCmNearClip(pcm, sNearClip);
    CPLCY *pcplcy = pcm->acpr[0].pcplcy;
    if (pcplcy != 0) {
        pcplcy->savedNearClip = sNearClip;
    }
}

extern "C" void SetCmFarClip(CM *pcm, f32 sFarClip)
{
    pcm->sFarClip = sFarClip;
    RecalcCmFrustrum(pcm);
}

extern "C" void SetCmNearFog(CM *pcm, f32 sNearFog)
{
    pcm->sNearFog = sNearFog;
    RecalcCmFrustrum(pcm);
}

extern "C" void SetCmFarFog(CM *pcm, f32 sFarFog)
{
    pcm->sFarFog = sFarFog;
    RecalcCmFrustrum(pcm);
}

extern "C" void SetCmUFogMax(CM *pcm, f32 uFogMax)
{
    pcm->uFogMax = uFogMax;
    RecalcCmFrustrum(pcm);
}

extern "C" void FilterColorRgba8_1ed278(RGBA *);

extern "C" void SetCmRgbaFog__FP2CMP4RGBA(CM *pcm, const RGBA *prgba)
{
    pcm->rgbaFog = *prgba;
    FilterColorRgba8_1ed278(&pcm->rgbaFog);
    RecalcCmFrustrum(pcm);
}

extern "C" void SetCmMrdRatio(CM *pcm, f32 rMrdRatio)
{
    pcm->rMrdRatio = rMrdRatio;
    RecalcCmFrustrum(pcm);
}

void JoltCm(CM *pcm, int nJolt)
{
    pcm->tJolt = g_2dded0.t;
    pcm->nJolt = nJolt;
}

extern "C" void *__as__6VECTORG9VU_VECTOR(void *, QW);

extern "C" void CombineEyeLookAtProj(const MATRIX4 *eye, const MATRIX4 *proj, MATRIX4 *out);

/* the view and view-projection matrices of one stereo eye (1 and 2; any other number is the centre) */
extern "C" void bevy_camera_cm_14f768(CM *pcm, int eye, const MATRIX4 *proj, MATRIX4 *out, MATRIX4 *view)
{
    float stereo = 0.0f;
    switch (eye) {
    case 1:
        stereo = pcm->sStereo;
        break;
    case 2:
        stereo = -pcm->sStereo;
        break;
    }
    VECTORQUAD position;
    position.q = ScaleAddX(pcm->mat.row[3], pcm->mat.row[1], VectorHolderFromFloat(stereo).m_q);
    const MATRIX4 *rotation = &pcm->mat;
    __as__6VECTORG9VU_VECTOR(&view->row[3], position.q);
    view->row[0] = rotation->row[0];
    view->row[1] = rotation->row[1];
    view->row[2] = rotation->row[2];
    view->mat[1][3] = 0.0f;
    view->mat[2][3] = 0.0f;
    view->mat[0][3] = 0.0f;
    view->mat[3][3] = 1.0f;
    CombineEyeLookAtProj(view, proj != 0 ? proj : &pcm->matProj, out);
}

/* whether the sphere is inside all four planes of the camera's frustum: every lane negative and none zero */
extern "C" int FInsideCmFrustrum(CM *pcm, QW pos, QW radius)
{
    return SphereMacFlags(*(QW *)&pcm->anormalFrustrumTranspose[0], *(QW *)&pcm->anormalFrustrumTranspose[1], *(QW *)&pcm->anormalFrustrumTranspose[2], VectorOnes(), pos, radius) == 0xF0;
}

/* Whether an object at `offset` from the camera is inside its draw distance (radius scaled by the camera's ratio), and in *pt how far it has
   faded: 1.0 up to 400 ratios inside the edge, then down to 0.0 at the edge. */
extern "C" int FInsideCmMrd(CM *pcm, QW offset, float *pt, float radius)
{
    float ratio = pcm->rMrd;
    float distanceSquared = LaneXInGeneralRegister(DotProduct(offset, offset));
    radius *= ratio;
    float outerSquared = radius * radius;
    if (outerSquared < distanceSquared)
        return 0;
    float inner = radius - ratio * 400.0f;
    float innerSquared = inner * inner;
    if (innerSquared < distanceSquared)
        *pt = (outerSquared - distanceSquared) / (outerSquared - innerSquared);
    else
        *pt = 1.0f;
    return 1;
}

extern "C" {
struct SLOTHEAP;

struct SLOTHEAP *CreateSlotheapSwAlign(struct SLOTHEAP *, s32, s32, s32);

extern s32 B_002DD2E0;

extern s32 B_002DD2E4;

extern s32 B_002DD2E8;

extern s32 B_002DD2EC;

extern s32 B_002DD2F0;

extern s32 B_002DD2F4;

extern struct SLOTHEAP B_004520A8;

extern struct SLOTHEAP B_004520D0;

extern struct SLOTHEAP B_004520F8;

extern struct SLOTHEAP B_00452120;

extern struct SLOTHEAP B_00452148;

extern struct SLOTHEAP B_00452170;

CM *CM_Construct(CM *);

void CM_Destruct(CM *, s32);

void cm__static_initialization_and_destruction_0(s32 initialize, s32 priority) {
    if (priority == 0xFFFF) {
        if (initialize != 0) {
            CM_Construct(&B_002DDF40);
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
        } else {
            CM_Destruct(&B_002DDF40, 2);
        }
    }
}
}

extern "C" {
void cm__static_initialization_and_destruction_0_14FA88(s32, s32);

void func_0014FA88(void) {
    cm__static_initialization_and_destruction_0_14FA88(1, 0xFFFF);
}
}

extern "C" {
void cm__static_initialization_and_destruction_0_14FAA8(s32, s32);

void func_0014FAA8(void) {
    cm__static_initialization_and_destruction_0_14FAA8(0, 0xFFFF);
}
}
