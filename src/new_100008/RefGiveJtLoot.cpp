#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct JT;
extern "C" void GiveJtLoot(JT *pjt, int idLoot);

extern "C" CRef RefGiveJtLoot(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int id;
    RefSetArgsFromSplice(1, args, aotyp, &id);
    CRef ref;
    ref.SetTag(TAGK_Void);
    GiveJtLoot((JT *)object, id);
    return ref;
}
