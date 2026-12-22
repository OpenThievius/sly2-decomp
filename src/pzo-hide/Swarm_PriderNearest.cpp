#include "types.h"
#include "ps2inline.h"
#include "vu0inline.h"
// the slot node nearest to pos by squared xyz distance; best starts at FLT_MAX, 0 when no node
extern "C" char *Swarm_PriderNearest(char *self, QW pos)
{
    float best = 3.402823466e+38f;
    char *nearest = 0;
    int count = *(int *)(self + 0x1C8);
    int index;
    for (index = 0; index < count; index++) {
        char *node = *(char **)(self + index * 0x30 + 0x1DC);
        if (node != 0) {
            QW target = VectorFromQuad(pos);
            for (; node != 0; node = *(char **)(node + 0x60)) {
                float distance = LaneXInGeneralRegister(SquaredLength(VectorSub(*(QW *)node, target)));
                if (distance < best) {
                    best = distance;
                    nearest = node;
                }
            }
        }
    }
    return nearest;
}
