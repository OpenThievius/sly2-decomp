#include "sly2.h"
#include "lsg.h"
struct Obj;
extern "C" int ClsgClipEdgeToObject(Obj *, QW, QW, int, LSG *);
extern "C" float g_bestKeyInit;
extern "C" Obj *PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(int flags, QW start, QW end, int count, Obj **list, LSG *out)
{
    float bestKey = 3.4028235e38f;
    Obj *best = 0;
    LSG buffer[2];
    for (int index = 0; index < count; index++) {
        Obj *object = list[index];
        int hits = ClsgClipEdgeToObject(object, start, end, 2, buffer);
        int first = 0;
        if (hits > 0 && buffer[0].as[0] == 0.0f) {
            if (flags & 1)
                first = 1;
        }
        if (first < hits && buffer[first].as[0] < bestKey) {
            bestKey = buffer[first].as[0];
            best = object;
            if (out != 0)
                *out = buffer[first];
        }
    }
    return best;
}
