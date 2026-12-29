#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct CM;
extern "C" void JoltCm(CM *pcm, int nJolt);

extern "C" CRef RefCallJoltCm(void *self, int count, CRef *args)
{
    int aotyp[1] = {0x1004};
    int nJolt;
    RefSetArgsFromSplice(1, args, aotyp, &nJolt);
    CRef ref;
    ref.SetTag(TAGK_Void);
    JoltCm((CM *)self, nJolt);
    return ref;
}
