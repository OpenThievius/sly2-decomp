#include "joy.h"
extern "C" s32 FButtonPressedWithin(struct JOY *pjoy, u32 grfbtn, f32 dt);
extern "C" int FVjoyButtonPressed(JOY *pjoy, int grfbtn) {
    return FButtonPressedWithin(pjoy, grfbtn, 0.0f) != 0;
}
