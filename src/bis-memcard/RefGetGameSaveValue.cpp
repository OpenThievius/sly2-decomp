extern "C" {
/* 0x2581C0: forwards its arguments to RefGetSaveValue with the global object, returns arg0 */
#include "sw.h"
#include "types.h"
extern SW B_003DD490;
void RefGetSaveValue(void *, void *, s32, s32);
s32 RefGetGameSaveValue(s32 arg0, s32 arg1, s32 arg2) {
    RefGetSaveValue((void *)arg0, ((int *)&B_003DD490.savevars), arg1, arg2);
    return arg0;
}
}
