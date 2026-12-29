// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "crv.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "tnfn.h"
#include "smp.h"
#include "vectorquad.h"
#include "tn.h"
#include "cm.h"
#include "jobmgr.h"
#include "cplcy.h"
#include "util_api.h"
#include "jt.h"
#include "util_splice_bif_api.h"
#include "gmath.h"
void GetTnfnNose(TNFN *step, CPDEFI *definition, VECTOR *nose, TN *tunnel);
float GLimitAbs(float value, float limit);

#define PI 3.1415927f
#define HALF_PI 1.5707964f
#define TWO_PI 6.2831855f
#define SHORTEST_LENGTH 0.0001f
#define SMALLEST_ANGLE 0.0001f
#define FTND_BOTH (FTND_FORWARD | FTND_REVERSE)
#define ATTACH_MODE_SPRING 2 // JT::attachMode while the camera's offset springs toward JT::field_0x500

// CM::fCut
enum CameraCut { CUT_NONE = 0, CUT_TO_ANGLES = 2 };

#define DEFINE_NO_SMOOTHING 1 // CPDEFI::grfcpd
#define NUDGE_CONE_NARROW 0.2617994f // 15 degrees: a right stick this close to an axis turns the camera about one axis only
#define NUDGE_CONE_WIDE 1.3089969f   // 75 degrees
#define MANUAL_ACTIVITY_INTERVAL 5.0f
#define FULL_FOLLOW_SPEED 600.0f // the focus's speed at which the camera's following reaches full strength
#define FULL_FOLLOW_SPEED_4CC 200.0f // the same while JT::field_0x4CC is not -1 and JT::attachKind is 0

union VU_SMP { QW q; VECTOR v; SMP smp; };
// joy.h's JOY, the fields read here (joy.h cannot be included beside tnfn.h: both bring a CLQ)
struct JOY {
    char unknown_0x0[0x103C];
    float xStick;
    float yStick;
    char unknown_0x1044[0x1070 - 0x1044];
    float xStickRight;
    float yStickRight;
    float uStickRight;
};

extern "C" void SetEmitterUnpositioned(AMB *pamb, LO *palo);
extern "C" {
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
void CheckFollowCameraTargetInSight(CPTN *);
void SpringCm__FfffP2CMP6VECTORP6VECTORP6VECTOR(CM *pcm, QW *ppos, VECTOR *pvel, QW target, float spring, float damping);
float GSmooth__FfffP3SMPPf(float, float, float, SMP *, float *);
void ComputeCameraZoneRailCoordinates(TN *tunnel, QW position, QW *localPosition, QW *direction);
float RadNormalize__Ff(float);

void CalculateTnPos__FP2TNP6VECTORffP3CLQP2LM4FTNDT1(TN *, float *, float, float, CLQ *, LM *, int, VECTOR *);
float atanf(float);
float atan2f(float, float);
float GLimitLm__FP2LMf(LM *, float);
struct LO;
s128 PosLoWorld(LO *plo);
struct AMB;
AMB *NewEmitter(s32 sfxid);
float ApproachAngleClampingVelocity(float, float, float, float, SMPA *, float *);
void bevy_camera_follow_activity(JOBMGR *mgr, int event, void *arg);
MATRIX4 *PmatLoWorld(LO *plo);
QW bevy_camera_follow_track_heading_weight(LO *from, LO *to, QW vector);
QW ComputeDirectionFromAngles(float, float, float);
void FindCptnClearEyePosition(CPTN *, QW, QW, VECTOR *);
QW ClipCmEye(CM *, QW, QW);
void DecomposeRotateMatrixPanTilt__FP7MATRIX3PfT1(MATRIX3 *, float *, float *);
void SetCmLookAt(CM *, QW, QW, float, float);


extern CM g_cm;
extern QW B_002DE220;
extern JOBMGR g_jobmgr;
extern QW g_2a2da0;
extern QW g_2a2dc0;
extern QW g_2a2dd0;
extern LM g_2bbb60;
extern int g_fCameraNoSightCut;
extern LM g_lmCameraTilt;
extern float g_dtCameraCutSettle;
extern float g_dtCameraManualHold;
extern float g_dpanAutoMax;
extern float g_rCameraPanStick;
extern float g_rCameraTiltStick;
extern float g_ddCameraMax;
extern CLQ g_clqCameraPanAuto;
extern LM g_lmCameraPanAuto;
extern SMP g_smpCameraFacingBase;
extern CLQ D_002C4220;
extern SMP g_smpCameraSmooth;
extern SMPA D_002C4240;
extern SMPA D_002C4250;
extern SMP g_smpCameraSpeedBase;
extern float g_rCameraDampScale;
extern float g_rCameraSpringScale;
extern float g_rCameraLookPanSpring;
extern float g_rCameraLookPanDamp;
extern float g_rCameraLookTiltSpring;
extern float g_rCameraLookTiltDamp;
}

static inline float fmax2(float a, float b) { return b > a ? b : a; }
static inline float fmin2(float a, float b) { return b < a ? b : a; }

static inline float EvaluateClq(const CLQ *pclq, float x) { return pclq->g0 + x * (pclq->g1 + x * pclq->g2); }

static inline QW NormalizeOrDefault(QW vector, QW fallback)
{
    QW length = SqrtX(SquaredLength(vector));
    if (LaneX(length) < SHORTEST_LENGTH)
        return fallback;
    return ScaleByReciprocalX(vector, length);
}

/* scales a vector to length 1 in place (the fallback when it is too short) and returns the length it had */
static inline float Normalize(QW *pvector, const QW *pfallback)
{
    QW vector = VectorFromQuad(*pvector);
    QW length = SqrtX(SquaredLength(vector));
    if (LaneXMoved(length) < SHORTEST_LENGTH)
        *pvector = *pfallback;
    else
        *pvector = ScaleByReciprocalX(vector, length);
    return LaneXMoved(length);
}

/* how far the push toward the tunnel's own view has come in since the last cut and the last manual turn, 0 to 1 */
static inline float PushFraction(TN *ptn, float dtCut, float dtManual)
{
    if (ptn->dtPushIn > 0.0f) {
        float g = GLimitLm__FP2LMf(&g_2bbb60, dtCut / ptn->dtPushIn);
        return g * GLimitLm__FP2LMf(&g_2bbb60, dtManual / ptn->dtPushIn);
    }
    if (dtCut > 0.0f && dtManual > 0.0f)
        return 1.0f;
    return 0.0f;
}

static inline void SpringCptnRadiusAndLook(CPTN *pcptn, float &radEye, float &dradLook)
{
    float gDamp = pcptn->ptnfn->gDamp * g_rCameraDampScale * g_2dded0.dt + 1.0f;
    float gSpring = pcptn->ptnfn->gSpring * g_rCameraSpringScale * g_2dded0.dt;
    pcptn->vrad = gDamp * pcptn->vrad + (radEye - pcptn->rad) * gSpring;
    radEye = pcptn->rad + pcptn->vrad * g_2dded0.dt;
    pcptn->vtilt = gDamp * pcptn->vtilt + (dradLook - pcptn->dradSpring) * gSpring;
    dradLook = pcptn->dradSpring + pcptn->vtilt * g_2dded0.dt;
}

/* The tunnel policy's update: places the camera on its sphere about the focus. It takes the pan and tilt of the tunnel's forward or
   reverse view, or runs free: turned by the right stick, or by the focus's motion and drawn toward a view, which it takes once it
   reaches it. Then it eases the radius and offsets, clips the eye against the world and sets the camera's look. */
void UpdateCptn(CPTN *pcptn, CPDEFI *pcpdefi, JOY *pjoy, float dt)
{
    VECTOR posNose;
    VECTORQUAD posTarget;
    VECTORQUAD vecHeading;
    VECTORQUAD dpos;
    VECTORQUAD dposT;
    VECTORQUAD posT;
    VECTORQUAD vecT;
    SMP smp;
    VU_SMP vecFacing;
    VECTOR vecUnused[6];
    float panFwd, tiltFwd, radFwd;
    float panRev, tiltRev, radRev;
    float panEye, tiltEye, radEye;
    float radCyl;
    float zCyl;
    float panCm;
    float tiltCm;

    float dtReal = g_2dded0.field_0x10;
    LO *palo = (LO *)pcptn->active;
    TN *ptn = pcptn->ptn;
    JT *pjt = FIsBasicDerivedFrom(palo, CID_JT) ? (JT *)palo : 0;
    CheckFollowCameraTargetInSight(pcptn);
    int grftnd;
    int fPullBack;
    int fPushIn;
    if (ptn) {
        grftnd = ptn->flags;
        fPullBack = ptn->fPullBack;
        fPushIn = ptn->fPushIn;
    } else {
        fPushIn = 0;
        grftnd = FTND_FREE;
        fPullBack = 0;
    }
    UpdateCameraZoneRailPosition(pcptn, pcpdefi);
    GetTnfnNose(pcptn->ptnfn, pcpdefi, &posNose, ptn);
    if (pjt && pjt->attachMode == ATTACH_MODE_SPRING)
        SpringCm__FfffP2CMP6VECTORP6VECTORP6VECTOR(&g_cm, (QW *)&g_cm.field_0x2E0, &g_cm.field_0x2F0,
                                                   VectorSub(pjt->field_0x500, *(QW *)&posNose), 8.0f, -6.0f);
    posTarget.q = VectorAdd(*(QW *)&posNose, B_002DE220);
    if (ptn && ptn->paloLook)
        pcpdefi->grfcpd &= ~DEFINE_NO_SMOOTHING;
    pcptn->gSmooth = GSmooth__FfffP3SMPPf(pcptn->gSmooth, (pcpdefi->grfcpd & DEFINE_NO_SMOOTHING) ? 0.0f : pcptn->ptnfn->gSmooth, g_2dded0.dt, &g_smpCameraSmooth, 0);
    pcptn->tCut = fmax2(pcpdefi->tMoveLast, pcptn->tCut);
    tiltRev = panRev = tiltFwd = panFwd = 0.0f;
    if (ptn && (grftnd & FTND_BOTH)) {
        ComputeCameraZoneRailCoordinates(ptn, *(QW *)&posNose, (QW *)&dpos.v, (QW *)&vecHeading.v);
        if (ptn->fCylinder) {
            ConvertOffsetToCylindrical(dpos.q, &dpos.v.x, &dpos.v.y, &dpos.v.z);
            if (!pcptn->fReset)
                dpos.v.x += GLimitAbs(RadNormalize__Ff(pcptn->panCylinder - dpos.v.x), ptn->dpanMax);
            pcptn->panCylinder = dpos.v.x;
        }
        if (grftnd & FTND_FORWARD) {
            CalculateTnPos__FP2TNP6VECTORffP3CLQP2LM4FTNDT1(ptn, &dpos.v.x, ptn->sClosest, pcptn->ptnfn->dsOffset, pcptn->ptnfn->aclq,
                                                           pcptn->ptnfn->alm, FTND_FORWARD, &dposT.v);
            ConvertOffsetToSpherical(VectorSub(dposT.q, posTarget.q), &panFwd, &tiltFwd, &radFwd);
        }
        if (grftnd & FTND_REVERSE) {
            CalculateTnPos__FP2TNP6VECTORffP3CLQP2LM4FTNDT1(ptn, &dpos.v.x, ptn->sClosest, pcptn->ptnfn->dsOffset, pcptn->ptnfn->aclq,
                                                           pcptn->ptnfn->alm, FTND_REVERSE, &dposT.v);
            ConvertOffsetToSpherical(VectorSub(dposT.q, posTarget.q), &panRev, &tiltRev, &radRev);
        }
    }
    if (pcptn->fReset)
        pcptn->ftnd = FTND_FREE;
    if (g_cm.fCut) {
        if (g_cm.fCut == CUT_TO_ANGLES) {
            pcptn->ftnd = FTND_FREE;
            pcptn->pan = g_cm.field_0x304;
            float tiltCut = g_cm.field_0x308 - atanf(pcptn->ptnfn->panLook * g_cm.yScreenRange);
            pcptn->tilt = GLimitLm__FP2LMf(&g_lmCameraTilt, tiltCut);
        } else if (!(grftnd & FTND_BOTH)) {
            pcptn->ftnd = FTND_FREE;
            pcptn->pan = pcpdefi->radHome;
            pcptn->tilt = pcptn->ptnfn->lmTilt.gMin;
        } else if (!(grftnd & FTND_REVERSE)) {
            pcptn->ftnd = FTND_FORWARD;
        } else if ((grftnd & FTND_FORWARD) == 0) {
            pcptn->ftnd = FTND_REVERSE;
        } else {
            float dpanFwd = RadNormalize__Ff(panFwd - pcpdefi->radHome);
            float dpanRev = RadNormalize__Ff(panRev - pcpdefi->radHome);
            if (__builtin_fabsf(dpanFwd) < __builtin_fabsf(dpanRev))
                pcptn->ftnd = FTND_FORWARD;
            else
                pcptn->ftnd = FTND_REVERSE;
        }
        pcptn->tCut = g_2dded0.t;
        pcptn->tManual = g_2dded0.t - g_dtCameraManualHold;
    }
    int ftnd = pcptn->ftnd;
    if (!(ftnd & grftnd) && ftnd > FTND_NONE && ftnd < FTND_BOTH)
        pcptn->ftnd = FTND_FREE;

    if (ptn && ptn->paloLook) {
        dposT.q = VectorSub(PosLoWorld(ptn->paloLook), pcpdefi->pos);
        dposT.v.z = 0.0f;
        float dist = Normalize(&dposT.q, &g_2a2dd0);
        float g = GLimit(EvaluateClq((CLQ *)&ptn->clqLook, dist), ptn->lmLook.gMin, ptn->lmLook.gMax);
        posT.q = VectorFromFloat(g);
        dpos.q = VectorScaleX(dposT.q, posT.q);
    } else {
        dpos.q = pcpdefi->vel;
    }

    float pan = pcptn->pan;
    float tilt = pcptn->tilt;
    if ((grftnd & FTND_FREE) && (pcptn->fManual || pjoy->uStickRight > 0.0f || pcptn->dpan != 0.0f || pcptn->dtilt != 0.0f)) {
        if (pcptn->ftnd != FTND_FREE)
            SetEmitterUnpositioned(NewEmitter(3), 0);
        if (pjoy->uStickRight > 0.0f)
            pcptn->fManual = 0;
        if (pcptn->fManual) {
            SMPA *psmpa;
            if (pjt && pjt->focusKind == 4)
                psmpa = &D_002C4250;
            else
                psmpa = &D_002C4240;
            pan = ApproachAngleClampingVelocity(pan, pcptn->dpan, pcptn->panManual, dtReal, psmpa, &pcptn->dpan);
            tilt = ApproachAngleClampingVelocity(tilt, pcptn->dtilt, pcptn->tiltManual, dtReal, psmpa, &pcptn->dtilt);
            if (pan == pcptn->panManual && tilt == pcptn->tiltManual)
                pcptn->fManual = 0;
        } else {
            float x = pjoy->xStickRight;
            float y = pjoy->yStickRight;
            float ddMax = g_ddCameraMax * dtReal;
            float dpanGoal = x * __builtin_fabsf(x) * g_rCameraPanStick;
            float dtiltGoal = y * __builtin_fabsf(y) * g_rCameraTiltStick;
            pcptn->dpan = GLimit(dpanGoal, pcptn->dpan - ddMax, pcptn->dpan + ddMax);
            pcptn->dtilt = GLimit(dtiltGoal, pcptn->dtilt - ddMax, pcptn->dtilt + ddMax);
            float angle = atan2f(__builtin_fabsf(pjoy->yStickRight), __builtin_fabsf(pjoy->xStickRight));
            if (angle < NUDGE_CONE_NARROW)
                pcptn->dtilt = 0.0f;
            else if (angle > NUDGE_CONE_WIDE)
                pcptn->dpan = 0.0f;
            pan = RadNormalize__Ff(pan + pcptn->dpan * dtReal);
            tilt = RadNormalize__Ff(tilt + pcptn->dtilt * dtReal);
            tilt = GLimitLm__FP2LMf(&g_lmCameraTilt, tilt);
            if (MANUAL_ACTIVITY_INTERVAL < g_2dded0.field_0x14 - g_jobmgr.tActivity) {
                g_jobmgr.tActivity = g_2dded0.field_0x14;
                bevy_camera_follow_activity(&g_jobmgr, 6, 0);
            }
        }
        pcptn->ftnd = FTND_FREE;
        pcptn->tManual = g_2dded0.t;
        pcptn->fLocked = 1;
    } else if (pcptn->ftnd == FTND_FREE) {
        dposT.v.x = pjoy->xStick;
        dposT.v.y = pjoy->yStick;
        dposT.v.z = 0.0f;
        QW dir = NormalizeOrDefault(dposT.q, g_2a2da0);
        posT.q = VectorSub(posTarget.q, g_cm.mat.row[3]);
        dposT.q = dir;
        posT.v.z *= 0.3f;
        float distCam = Normalize(&posT.q, &g_2a2da0);
        int ifollow;
        if (!ptn || (ifollow = ptn->ifollow) == TNFOLLOW_DEFAULT)
            ifollow = pcpdefi->cfk;
        switch (ifollow) {
        case TNFOLLOW_ACROSS:
            vecT.q = CrossProduct(g_2a2dc0, posT.q);
            break;
        case TNFOLLOW_ALONG:
            vecT = posT;
            break;
        }
        QW axis = NormalizeOrDefault(vecT.q, g_2a2da0);
        vecT.q = axis;
        float dpanAuto = GLimitAbs(LaneX(DotProduct(dpos.q, axis)) / distCam, g_dpanAutoMax) * pcptn->gSmooth;
        dpanAuto *= GLimit(EvaluateClq(&g_clqCameraPanAuto, dposT.v.y), g_lmCameraPanAuto.gMin, g_lmCameraPanAuto.gMax);
        dpanAuto *= GLimit(EvaluateClq(&D_002C4220, g_2dded0.t - pcptn->tManual), g_2bbb60.gMin, g_2bbb60.gMax);
        float panAuto = RadNormalize__Ff(pan + dpanAuto * g_2dded0.dt);
        float gSpeed = fmin2(1.0f, LaneX(SqrtX(SquaredLengthXy(dpos.q))) * (1.0f / FULL_FOLLOW_SPEED));
        float tiltAuto;
        if (gSpeed > 0.1f) {
            smp.svFast = g_smpCameraSpeedBase.svFast * gSpeed;
            smp.svSlow = g_smpCameraSpeedBase.svSlow * gSpeed;
            smp.dtFast = g_smpCameraSpeedBase.dtFast;
            tiltAuto = RadSmooth__FfffP3SMPPf(tilt, GLimitLm__FP2LMf(&pcptn->ptnfn->lmTilt, tilt), g_2dded0.dt, &smp, 0);
        } else {
            tiltAuto = tilt;
        }
        if (!(grftnd & FTND_BOTH)) {
            pan = panAuto;
            tilt = tiltAuto;
        } else {
            float w;
            float panGoal;
            float tiltGoal;
            if (!ptn->pcrv && !ptn->fFakeCylinder) {
                w = 1.0f;
                panGoal = panFwd;
                tiltGoal = tiltFwd;
            } else if (pjt && ptn == pjt->ptnAttach) {
                w = 3.0f;
                panGoal = panFwd;
                tiltGoal = tiltFwd;
            } else if (pcptn->ftnd == FTND_FORWARD) {
                w = 1.0f;
                panGoal = panFwd;
                tiltGoal = tiltFwd;
            } else if (pcptn->ftnd == FTND_REVERSE) {
                panGoal = panRev;
                w = 1.0f;
                tiltGoal = tiltRev;
            } else {
                vecFacing.q = *(QW *)PmatLoWorld(palo);
                vecFacing.v.z = 0.0f;
                vecFacing.q = NormalizeOrDefault(vecFacing.q, g_2a2da0);
                vecHeading.q = bevy_camera_follow_track_heading_weight(ptn, 0, vecHeading.q);
                float dot = LaneX(DotProduct(vecFacing.q, vecHeading.q));
                w = dot * dot * (3.0f - (__builtin_fabsf(dot) + __builtin_fabsf(dot)));
                if (!(grftnd & FTND_REVERSE) || dot > 0.0f) {
                    panGoal = panFwd;
                    tiltGoal = tiltFwd;
                } else {
                    panGoal = panRev;
                    tiltGoal = tiltRev;
                }
            }
            float gFollow;
            if (pjt) {
                if (pjt->field_0x4CC != -1 && !pjt->attachKind)
                    gFollow = fmin2(1.0f, LaneX(SqrtX(SquaredLengthXy(dpos.q))) * (1.0f / FULL_FOLLOW_SPEED_4CC));
                else
                    gFollow = fmin2(1.0f, LaneX(SqrtX(SquaredLengthXy(dpos.q))) * (1.0f / FULL_FOLLOW_SPEED));
            } else {
                gFollow = 0.0f;
            }
            gFollow *= pcptn->ptnfn->gFollow;
            if (fPushIn) {
                float dtCut = g_2dded0.t - (pcptn->tCut + g_dtCameraCutSettle);
                float dtManualPush = g_2dded0.t - (pcptn->tManual + g_dtCameraManualHold);
                float g = PushFraction(ptn, dtCut, dtManualPush);
                g *= ptn->gPushIn;
                if (gFollow * w < g) {
                    w = 1.0f;
                    gFollow = g;
                }
            }
            if (fPullBack && !pcptn->fLocked) {
                float g;
                if (ptn->dtPullBack > 0.0f)
                    g = GLimitLm__FP2LMf(&g_2bbb60, (g_2dded0.t - ptn->tTns) / ptn->dtPullBack);
                else
                    g = 1.0f;
                float gBack = g * ptn->gPullBack;
                if (gFollow * w < gBack) {
                    w = 1.0f;
                    gFollow = gBack;
                }
            }
            vecFacing.smp.svFast = g_smpCameraFacingBase.svFast * gFollow;
            vecFacing.smp.svSlow = g_smpCameraFacingBase.svSlow * gFollow;
            vecFacing.smp.dtFast = g_smpCameraFacingBase.dtFast;
            float panFollow = RadSmooth__FfffP3SMPPf(pan, RadNormalize__Ff(pan + RadNormalize__Ff(panGoal - pan)), g_2dded0.dt, &vecFacing.smp, 0);
            float tiltFollow = RadSmooth__FfffP3SMPPf(tilt, RadNormalize__Ff(tilt + RadNormalize__Ff(tiltGoal - tilt)), g_2dded0.dt, &vecFacing.smp, 0);
            float dpanFollow = __builtin_fabsf(RadNormalize__Ff(panGoal - panFollow));
            if (__builtin_fabsf(RadNormalize__Ff(panGoal - panAuto)) < dpanFollow)
                panFollow = panAuto;
            float dtiltFollow = __builtin_fabsf(RadNormalize__Ff(tiltGoal - tiltFollow));
            if (__builtin_fabsf(RadNormalize__Ff(tiltGoal - tiltAuto)) < dtiltFollow)
                tiltFollow = tiltAuto;
            float dpanA = RadNormalize__Ff(panAuto - pan);
            float dpanF = RadNormalize__Ff(panFollow - pan);
            pan = RadNormalize__Ff(pan + (1.0f - w) * dpanA + w * dpanF);
            float dtiltA = RadNormalize__Ff(tiltAuto - tilt);
            float dtiltF = RadNormalize__Ff(tiltFollow - tilt);
            tilt = RadNormalize__Ff(tilt + (1.0f - w) * dtiltA + w * dtiltF);
            if (!pcptn->fReset) {
                CRV *pcrv = pcptn->ptn->pcrv;
                if (!pcrv || pcrv->crvk || pcrv->ccv < 3) {
                    if (grftnd & FTND_FORWARD) {
                        if ((RadNormalize__Ff(pcptn->pan - pcptn->panFwd) * RadNormalize__Ff(pan - panFwd) <= 0.0f ||
                             __builtin_fabsf(RadNormalize__Ff(pan - panFwd)) < SMALLEST_ANGLE) &&
                            __builtin_fabsf(RadNormalize__Ff(pan - panFwd)) < HALF_PI) {
                            if ((RadNormalize__Ff(pcptn->tilt - pcptn->tiltFwd) * RadNormalize__Ff(tilt - tiltFwd) <= 0.0f ||
                                 __builtin_fabsf(RadNormalize__Ff(tilt - tiltFwd)) < SMALLEST_ANGLE) &&
                                __builtin_fabsf(RadNormalize__Ff(tilt - tiltFwd)) < HALF_PI) {
                                pcptn->ftnd = FTND_FORWARD;
                                pcptn->fLocked = 1;
                                goto done;
                            }
                        }
                    }
                    if (grftnd & FTND_REVERSE) {
                        if ((RadNormalize__Ff(pcptn->pan - pcptn->panRev) * RadNormalize__Ff(pan - panRev) <= 0.0f ||
                             __builtin_fabsf(RadNormalize__Ff(pan - panRev)) < SMALLEST_ANGLE) &&
                            __builtin_fabsf(RadNormalize__Ff(pan - panRev)) < HALF_PI) {
                            if ((RadNormalize__Ff(pcptn->tilt - pcptn->tiltRev) * RadNormalize__Ff(tilt - tiltRev) <= 0.0f ||
                                 __builtin_fabsf(RadNormalize__Ff(tilt - tiltRev)) < SMALLEST_ANGLE) &&
                                __builtin_fabsf(RadNormalize__Ff(tilt - tiltRev)) < HALF_PI) {
                                pcptn->ftnd = FTND_REVERSE;
                                pcptn->fLocked = 1;
                            }
                        }
                    }
                }
            }
        }
    }
done:
    float tiltLook;
    float panLook;
    switch (pcptn->ftnd) {
    case FTND_FORWARD:
        panEye = panFwd;
        tiltEye = tiltFwd;
        radEye = radFwd;
        tiltLook = pcptn->ptnfn->tiltLook;
        panLook = pcptn->ptnfn->panLook;
        break;
    case FTND_REVERSE:
        panEye = panRev;
        tiltEye = tiltRev;
        radEye = radRev;
        tiltLook = -pcptn->ptnfn->tiltLook;
        panLook = pcptn->ptnfn->panLook;
        break;
    case FTND_FREE:
        panEye = pan;
        tiltEye = tilt;
        if (!(grftnd & FTND_BOTH)) {
            radEye = __builtin_fabsf(pcptn->ptnfn->dsOffset);
            tiltLook = pcptn->ptnfn->tiltLook;
            panLook = pcptn->ptnfn->panLook;
        } else {
            float u;
            if (!(grftnd & FTND_REVERSE)) {
                u = 1.0f;
            } else if ((grftnd & FTND_FORWARD) == 0) {
                u = 0.0f;
            } else {
                if (panFwd > pcptn->pan && panRev > pcptn->pan) {
                    if (panRev < panFwd)
                        panFwd -= TWO_PI;
                    else
                        panRev -= TWO_PI;
                } else if (panFwd < pcptn->pan && panRev < pcptn->pan) {
                    if (panFwd < panRev)
                        panFwd += TWO_PI;
                    else
                        panRev += TWO_PI;
                }
                u = (pcptn->pan - panRev) / (panFwd - panRev);
                u = u * u * (3.0f - (u + u));
            }
            float tiltLookFwd = pcptn->ptnfn->tiltLook;
            radEye = u * radFwd + (1.0f - u) * radRev;
            panLook = pcptn->ptnfn->panLook;
            tiltLook = u * tiltLookFwd + (1.0f - u) * -tiltLookFwd;
        }
        break;
    }
    if (g_cm.fCut) {
        pcptn->vrad = pcptn->vtilt = 0.0f;
    } else {
        SpringCptnRadiusAndLook(pcptn, radEye, panLook);
    }
    dposT.q = ComputeDirectionFromAngles(panEye, tiltEye, radEye);
    posT.q = VectorAdd(posTarget.q, dposT.q);
    if (!ptn || !ptn->fNoSightCut) {
        if (g_cm.fCut)
            FindCptnClearEyePosition(pcptn, posTarget.q, posT.q, &posT.v);
        else if (!g_fCameraNoSightCut)
            posT.q = ClipCmEye(&g_cm, pcptn->posEye, posT.q);
    }
    dposT.q = VectorSub(posT.q, posTarget.q);
    ConvertOffsetToSpherical(dposT.q, &panEye, &tiltEye, &radEye);
    pcptn->posEye = posT.q;
    vecT.q = VectorFromFloat((radEye + g_cm.sNearClip) / radEye);
    posT.q = VectorAdd(posTarget.q, VectorScaleX(dposT.q, vecT.q));
    float panOffset = atanf(tiltLook * g_cm.xScreenRange);
    float tiltOffset = -atanf(panLook * g_cm.yScreenRange);
    if (pcptn->fReset) {
        if (g_cm.fCut) {
            pcptn->dpanLook = pcptn->dtiltLook = 0.0f;
        } else {
            ConvertOffsetToCylindrical(dposT.q, 0, &radCyl, &zCyl);
            DecomposeRotateMatrixPanTilt__FP7MATRIX3PfT1((MATRIX3 *)&g_cm.mat, &panCm, &tiltCm);
            float panEyeCm = RadNormalize__Ff(panEye + PI + panOffset);
            float tiltEyeCm = RadNormalize__Ff(atan2f(-zCyl, radCyl) + tiltOffset);
            pcptn->dpanLook = RadNormalize__Ff(panCm - panEyeCm);
            pcptn->dtiltLook = RadNormalize__Ff(tiltCm - tiltEyeCm);
        }
        pcptn->vpanLook = pcptn->vtiltLook = 0.0f;
    } else {
        pcptn->vpanLook = pcptn->vpanLook + (pcptn->dpanLook * g_rCameraLookPanSpring + pcptn->vpanLook * g_rCameraLookPanDamp) * g_2dded0.dt;
        pcptn->vtiltLook = pcptn->vtiltLook + (pcptn->dtiltLook * g_rCameraLookTiltSpring + pcptn->vtiltLook * g_rCameraLookTiltDamp) * g_2dded0.dt;
        pcptn->dpanLook = pcptn->dpanLook + pcptn->vpanLook * g_2dded0.dt;
        pcptn->dtiltLook = pcptn->dtiltLook + pcptn->vtiltLook * g_2dded0.dt;
    }
    SetCmLookAt(&g_cm, posT.q, posTarget.q, panOffset + pcptn->dpanLook, tiltOffset + pcptn->dtiltLook);
    pcptn->dradSpring = panLook;
    pcptn->pan = panEye;
    pcptn->tilt = tiltEye;
    pcptn->rad = radEye;
    pcptn->panFwd = panFwd;
    pcptn->tiltFwd = tiltFwd;
    pcptn->panRev = panRev;
    pcptn->tiltRev = tiltRev;
    pcptn->fReset = 0;
}
