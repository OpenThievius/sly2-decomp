#include "vu0inline.h"
#include "ps2inline.h"
#include "sly2.h"
#include "stepguard.h"
#include "clq.h"
extern "C" {
struct LO;
s128 PosLoWorld(LO *plo);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
int FIsGuardPriorityClass(void *, void *);
int FIsGuardIgnoredClass(void *, void *);
int FIsGuardFleeClass(STEPGUARD *self, BASIC *pbasic);
extern CLQ D_FLT_002C3D70;
extern CLQ D_FLT_002C3D80;
}
extern "C" void *PloPickGuardTarget(STEPGUARD *guard)
{
    void *best = 0;
    LO *current = guard->field_0x390;
    if (current != 0 && ((int)(current->grfo >> 60) & 1)) {
        best = current;
    } else {
        float bestDistance = 3.4028235e38f;
        QW origin = PosLoWorld(guard);
        for (int index = 0; index < guard->psensor->centry; index++) {
            SENSORENTRY *entry = &guard->psensor->aentry[index];
            LO *object = entry->plo;
            if (object == 0)
                continue;
            if (entry->state == 0) {
                if (guard->mode != 0x22 && guard->mode != 0x25)
                    continue;
                if (FIsBasicDerivedFrom(object, CID_STEPGUARD) == 0)
                    continue;
            }
            if (FIsGuardIgnoredClass(guard, object) != 0)
                continue;
            if (FIsGuardFleeClass(guard, object) != 0)
                return object;
            QW position = PosLoWorld(object);
            float distance = LaneX(SqrtX(SquaredLength(VectorSub(origin, position))));
            if (object == guard->pbasicAlert)
                distance = D_FLT_002C3D70.g0 + distance * (D_FLT_002C3D70.g1 + distance * D_FLT_002C3D70.g2);
            if (guard->mode == 0x22 || guard->mode == 0x25) {
                if (FIsBasicDerivedFrom(object, CID_STEPGUARD) != 0)
                    distance = D_FLT_002C3D80.g0 + distance * (D_FLT_002C3D80.g1 + distance * D_FLT_002C3D80.g2);
            }
            if (FIsGuardPriorityClass(guard, object) != 0) {
                if (best != 0 && FIsGuardPriorityClass(guard, best) == 0) {
                    bestDistance = distance;
                    best = object;
                    continue;
                }
            } else if (best != 0 && FIsGuardPriorityClass(guard, best) != 0) {
                continue;
            }
            if (distance < bestDistance) {
                bestDistance = distance;
                best = object;
            }
        }
    }
    return best;
}
