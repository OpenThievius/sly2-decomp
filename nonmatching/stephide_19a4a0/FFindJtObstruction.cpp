#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
struct SW;
struct LSG_19AE00 { QW pos; char pad0[0x34]; float g; char pad1[0x18]; };
struct L_19AE00 { QW cur; LSG_19AE00 hit; int frame; int cgeom; int apso; };
extern SW B_003DD490;
extern "C" {
void CStackFrame_Construct(void *);
void CStackFrame_Destructor(void *, int);
void bevy_camera_follow_push_out(SW *, QW, QW, int, int, int *, int *);
void EvaluateBezierPos__FfffP6VECTORN63(float, float, float, QW, QW, QW, QW, QW *, QW *, QW *);
int PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(int, QW, QW, int, int, LSG_19AE00 *);
}
extern "C" int FFindJtObstruction(int unused, int filterA, int filterB, QW p0, QW q0, QW p1, QW q1, QW *pextra, float tMax)
{
    L_19AE00 l;
    CStackFrame_Construct(&l.frame);
    QW low, high;
    if (pextra != 0) {
        low = VectorMiniXyz(p1, *pextra);
        high = VectorMaxXyz(p1, *pextra);
        low = VectorMiniXyz(p0, low);
        high = VectorMaxXyz(p0, high);
    } else {
        low = p0;
        high = p1;
    }
    bevy_camera_follow_push_out(&B_003DD490, low, high, filterA, filterB, &l.cgeom, &l.apso);
    float t = 0.0f;
    QW prev;
    for (;;) {
        EvaluateBezierPos__FfffP6VECTORN63(tMax, t, 1.0f, p0, q0, p1, q1, &l.cur, 0, 0);
        if (t != 0.0f) {
            if (PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(0, prev, l.cur, l.cgeom, l.apso, &l.hit) != 0) {
                if (LaneX(SqrtX(SquaredLength(VectorSub(l.hit.pos, p1)))) > 100.0f) {
                    CStackFrame_Destructor(&l.frame, 2);
                    return 1;
                }
            }
        }
        prev = l.cur;
        if (t == tMax) break;
        float next = t + 0.1f;
        t = next < tMax ? next : tMax;
    }
    if (pextra != 0) {
        if (PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(0, p1, *pextra, l.cgeom, l.apso, &l.hit) != 0) {
            if (l.hit.g != 1.0f) {
                if (LaneX(SqrtX(SquaredLength(VectorSub(l.hit.pos, *pextra)))) > 50.0f) {
                    CStackFrame_Destructor(&l.frame, 2);
                    return 1;
                }
            }
        }
    }
    CStackFrame_Destructor(&l.frame, 2);
    return 0;
}
