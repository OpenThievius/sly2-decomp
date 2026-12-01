#include "sly2.h"
#include "vu0inline.h"
struct SO { char pad[0x218]; QW *ppos; int unk; float half; };
extern "C" QW *PmatLoWorld(SO *);
extern "C" QW PosLoWorld(SO *);
extern "C" const int D_002C3CC8[2][3];
void func_002057E8(SO *pso, QW (*out)[3])
{
    struct Frame { QW apos[5]; QW junk; QW base; QW rowx; QW rowy; } f;
    f.base = *pso->ppos;
    QW *pmat = PmatLoWorld(pso);
    f.rowx = pmat[0];
    QW *pmat2 = PmatLoWorld(pso);
    f.rowy = pmat2[1];
    f.apos[0] = PosLoWorld(pso);
    float half = pso->half;
    QW scalePositive = VectorFromFloat(half);
    f.junk = scalePositive;
    QW rowyPositive = VectorScaleX(f.rowy, scalePositive);
    QW scaleNegative = VectorFromFloat(-half);
    QW rowxNegative = VectorScaleX(f.rowx, scaleNegative);
    QW rowxPositive = VectorScaleX(f.rowx, scalePositive);
    QW rowyNegative = VectorScaleX(f.rowy, scaleNegative);
    f.junk = scaleNegative;
    f.apos[1] = VectorAdd(f.base, rowxPositive);
    f.apos[2] = VectorAdd(f.base, rowyPositive);
    f.apos[3] = VectorAdd(f.base, rowxNegative);
    f.apos[4] = VectorAdd(f.base, rowyNegative);
    for (unsigned i = 0; i < 2; i++)
        for (unsigned j = 0; j < 3; j++)
            out[i][j] = f.apos[D_002C3CC8[i][j]];
}
