#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void AddTaskAnim(BASIC *, int state, int oid, int oidSel, int oidAnim, int fGated, int levelRow);
extern const ARGTYPES<6> RO_002A4018;

extern "C" CRef RefCallAddTaskAnim(BASIC *object, int count, CRef *args)
{
    ARGTYPES<6> aotyp = RO_002A4018;
    int state;
    int oid;
    int oidSel;
    int oidAnim;
    int fGated;
    int levelRow;
    RefSetArgsFromSplice(6, args, &aotyp, &state, &oid, &oidSel, &oidAnim, &fGated, &levelRow);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddTaskAnim(object, state, oid, oidSel, oidAnim, fGated, levelRow);
    return ref;
}
