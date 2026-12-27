#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

extern "C" void SetSndbankMasterVolume(void *, float);

CRef RefCallSetSndbankMasterVolume(void *object, int count, CRef *args)
{
    int aotyp[1] = {1};
    float volume;
    RefSetArgsFromSplice(1, args, aotyp, &volume);
    CRef result;
    result.SetTag(TAGK_Void);
    SetSndbankMasterVolume(object, volume);
    return result;
}
