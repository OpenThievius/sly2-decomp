#include "types.h"
#include "cprog.h"
extern "C" {
void ClearFrameBuffers__Fv(void);
void Draw__5CProg(CPROG *);
void SetRemain__5CProgi(CPROG *prog, int remain)
{
    if (prog->field_0x0 != 0) {
        if (prog->total == 0) {
            prog->total = remain;
            prog->max = remain * 2;
            ClearFrameBuffers__Fv();
            prog->remaining = remain;
        } else {
            if (prog->remaining == remain)
                prog->mode++;
            else
                prog->mode = 0;
            prog->remaining = remain;
        }
        Draw__5CProg(prog);
    }
}
}
