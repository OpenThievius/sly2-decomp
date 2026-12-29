#include "blot.h"

extern "C" s32 FBlotNotShowing(BLOT *pblot) {
    return pblot->blots < BLOT_STATE_VISIBLE && pblot->field_0x64 < WANTED_BLOT_VISIBLE;
}
