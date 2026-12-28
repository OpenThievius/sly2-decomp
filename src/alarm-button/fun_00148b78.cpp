#include "sly2.h"
#include "button.h"
extern char B_002DEB30[];
extern "C" int func_00161F10(char *, u8 *, int, s32 *, int, int);
/* queues a task state request on the button */
extern "C" void func_00148B78(BTN *pbtn, int oid, int state)
{
    func_00161F10(B_002DEB30, pbtn->ataskreq, 4, &pbtn->ctaskreq, oid, state);
}
