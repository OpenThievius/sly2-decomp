#include "sly2.h"
#include "vu0inline.h"
#include "crv.h"
#include "act_api.h"
#include "jt.h"
#include "lsg.h"
#include "xmg.h"
#include "types.h"
float GModPositive(float value, float modulus);

struct ACTADJ;

extern "C" {
extern QW g_2a2dd0;
f32 SMinCrv(struct CRV *crv);
f32 SMaxCrv(struct CRV *crv);

void GetPathPosFromS(struct CRV *pcrv, QW *ppos, QW *pnormTangent, f32 s);
struct LO;
QW ConvertAloPos(LO *from, LO *to, QW position);
int ClsgClipEdgeToSphere__FP6VECTORfT0T0iP3LSG(QW, f32, QW, QW, int, LSG *);
}

/* Sets the offset toward the place on the rail pxmg->ds ahead of the player, clipped to the sphere; the zero offset unless fRail. */
void MatchJtXmgRail__FP2JTP3XMGP6ACTADJ(JT *pjt, XMG *pxmg, ACTADJ *pactadj)
{
    if (pxmg->fRail == 0) {
        SetActadjOffset(pactadj, g_2a2dd0);
        return;
    }
    CRV *pcrv = (CRV *)pjt->field_0x4D4;
    f32 ds = pxmg->ds;
    if (pjt->fAttachReverse != 0)
        ds = -ds;
    f32 sMin = SMinCrv(pcrv);
    f32 sMax = SMaxCrv(pcrv);
    f32 s;
    if (pcrv->closed != 0) {
        s = GModPositive(pjt->valueAttach + ds, sMax);
    } else {
        s = pjt->valueAttach + ds;
        if (s < sMin)
            s = sMin;
        else if (sMax < s)
            s = sMax;
    }
    union { QW qw; VECTOR vec; } pos;
    LSG lsg;
    GetPathPosFromS(pcrv, &pos.qw, 0, s);
    pos.qw = ConvertAloPos(0, pjt, pos.qw);
    if (ClsgClipEdgeToSphere__FP6VECTORfT0T0iP3LSG(pxmg->posB, pxmg->radius, pxmg->posA, pos.qw, 1, &lsg) > 0)
        SetActadjOffset(pactadj, VectorSub(lsg.apos[1], pxmg->posA));
}
