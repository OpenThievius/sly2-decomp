#include "sw.h"
#include "types.h"
extern SW B_003DD490;
extern "C" {
void RefSetSaveValue(s32, void *, s32, s32, s32);

s32 RefSetGameSaveValue(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    RefSetSaveValue(arg0, ((int *)&B_003DD490.savevars), arg1, arg2, arg3);
    return arg0;
}

}
