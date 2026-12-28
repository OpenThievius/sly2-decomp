#include "types.h"
struct ITEMLIST8 { u8 unknown_0x0[0x90]; s32 count; s32 *items; };
extern "C" void func_00173398(ITEMLIST8 *obj, int item)
{
    int n = obj->count;
    if (n < 8) {
        obj->items[n] = item;
        obj->count = n + 1;
    }
}
