#include "sly2.h"
#include "cref.h"
#include "lo.h"
#include "refsplice.h"
/* An LO subclass (0x110 bytes) whose own subclasses add Slot49 and Slot50. */
struct LO126 : LO {
    virtual void Slot49();
    virtual void Slot50();
};
extern "C" CRef func_0010DB78(LO126 *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    object->Slot50();
    return ref;
}
