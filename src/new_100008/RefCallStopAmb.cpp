#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct AMB;
extern "C" void StopAmb(AMB *pamb, float fadeSeconds);

extern "C" CRef RefCallStopAmb(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {1};
    float arg0;
    RefSetArgsFromSplice(1, args, aotyp, &arg0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    StopAmb((AMB *)object, arg0);
    return ref;
}
