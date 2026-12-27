#include "blot.h"

extern "C" s32 func_002121C8(BLOT *pblot) {
    return pblot->blots < BLOT_STATE_VISIBLE && pblot->field_0x64 < WANTED_BLOT_VISIBLE;
}
