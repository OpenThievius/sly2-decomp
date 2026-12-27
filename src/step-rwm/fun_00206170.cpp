#include "sly2.h"
#include "alo.h"

extern "C" void func_00206170(ALO *palo)
{
    s32 *argv[1];
    s32 value;
    palo->Slot26(0);
    value = 0;
    argv[0] = &value;
    palo->HandleSpliceEvent(0xE, 1, 1, (sptr)argv, 0);
}
