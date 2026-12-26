#include "types.h"
#include "cprog.h"
// 0x1C8DB8 EndCProg   (Sly 1: CProg::End)
extern "C" void End__5CProg(CPROG *prog)
{
    prog->field_0x0 = 0;
    prog->mode = 0;
    prog->remaining = 0;
    prog->total = 0;
    prog->max = 0;
    prog->field_0x10 = 0;
}
