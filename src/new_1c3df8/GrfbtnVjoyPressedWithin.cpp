#include "types.h"
#include "clock.h"
#include "joy.h"

extern "C" {

s32 GrfbtnVjoyPressedWithin(JOY *pjoy, u32 grfbtn, f32 dtWithin) {
    f32 *ptButton;

    f32 tNow = g_2dded0.t;
    u32 grfbtnLeft = grfbtn;
    s32 grfbtnWithin = 0;
    s32 ibtn = 0;
    if (grfbtnLeft != 0) {
        ptButton = pjoy->tButton;
        do {
            if ((grfbtnLeft & 1) && ((tNow - *ptButton) <= dtWithin)) {
                grfbtnWithin |= 1 << ibtn;
            }
            grfbtnLeft >>= 1;
            ptButton += 1;
            ibtn += 1;
        } while (grfbtnLeft != 0);
    }
    return grfbtnWithin;
}

}
