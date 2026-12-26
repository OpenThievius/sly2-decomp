#include "so.h"
#include "sw.h"
#include "ro.h"
extern SW B_003DD490;
extern "C" void func_001A4478(SW *, int, RO *);
extern "C" void func_001F3C10(SO *self)
{
    RO *node = self->field_0x134;
    if (node != 0 && node->field_0xC != B_003DD490.field_0x3D60) {
        func_001A4478(&B_003DD490, 0, node);
        self->field_0x134->field_0xC = B_003DD490.field_0x3D60;
    }
}
