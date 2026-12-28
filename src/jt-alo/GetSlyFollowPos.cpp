#include "types.h"
#include "ps2inline.h"
#include "sly.h"
extern "C" {
void func_00141588(SLY *, QW *);
struct LO;
s128 PosLoWorld(LO *plo);
}
extern "C" void GetSlyFollowPos(SLY *psly, QW *ppos)
{
    switch (psly->jts) {
    case 3:
        func_00141588(psly, ppos);
        ((VECTOR *)ppos)->z = FloatFromWord(LaneWordZ(PosLoWorld(psly->ploJtcs))) + -175.0f;
        break;
    case 0x16:
        func_00141588(psly, ppos);
        ((VECTOR *)ppos)->z = FloatFromWord(LaneWordZ(PosLoWorld(psly->ploJtcs))) + -100.0f;
        break;
    case 0x15:
        *ppos = PosLoWorld(psly);
        break;
    default:
        func_00141588(psly, ppos);
        break;
    }
}
