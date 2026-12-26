#include "types.h"
#include "clock.h"
#include "joy.h"

extern "C" {

s32 GrfbtnVjoyPressedWithin(JOY *pjoy, u32 grfbtn, f32 dtWithin) {
    f32 tNow;
    f32 *ptButton;
    s32 grfbtnWithin;
    s32 ibtn;
    u32 grfbtnLeft;

    tNow = g_2dded0.t;
    grfbtnLeft = grfbtn;
    grfbtnWithin = 0;
    ibtn = 0;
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
