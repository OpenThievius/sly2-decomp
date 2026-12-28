#include "sly2.h"
#include "cref.h"
#include "jt.h"
#include "refsplice.h"

extern "C" CRef bevy_game_methods_cls_10b028(JT *object, int count, CRef *args)
{
    int aotyp[1] = {0x1057};
    int mode;
    RefSetArgsFromSplice(1, args, aotyp, &mode);
    CRef ref;
    ref.SetTag(TAGK_Void);
    object->SetMode(mode);
    return ref;
}
