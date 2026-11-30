#include "types.h"
#include "clock.h"

typedef struct RefCell { s32 tag; f32 value; } RefCell;


RefCell *func_00123A08(RefCell *arg0) {
    arg0->value = g_2dded0.t;
    arg0->tag = 0x16;
    return arg0;
}
