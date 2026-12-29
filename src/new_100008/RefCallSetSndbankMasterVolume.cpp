#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct SNDSYSTEM;
extern "C" void SetSndbankMasterVolume(SNDSYSTEM *self, float gVolume);

extern "C" CRef RefCallSetSndbankMasterVolume(void *object, int count, CRef *args)
{
    int aotyp[1] = {1};
    float volume;
    RefSetArgsFromSplice(1, args, aotyp, &volume);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetSndbankMasterVolume((SNDSYSTEM *)object, volume);
    return ref;
}
