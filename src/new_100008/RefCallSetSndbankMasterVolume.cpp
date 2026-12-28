#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

extern "C" void SetSndbankMasterVolume(void *, float);

extern "C" CRef RefCallSetSndbankMasterVolume(void *object, int count, CRef *args)
{
    int aotyp[1] = {1};
    float volume;
    RefSetArgsFromSplice(1, args, aotyp, &volume);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetSndbankMasterVolume(object, volume);
    return ref;
}
