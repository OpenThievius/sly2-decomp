#include "sw.h"
#include "blot.h"
#include "po_screen_api.h"
extern SW B_003DD490;
extern "C" {
extern s32 g_2be538;
s32 func_002127C8(void) {
    s32 age;
    for (BLOTSTREAM *pstream = (BLOTSTREAM *)B_003DD490.slStream.pvFirst; pstream != 0; pstream = pstream->pnext) {
        BLOT *pblot = pstream->pblot;
        if (pblot->blots == BLOT_STATE_RELEASED) continue;
        if (pblot->blots == BLOT_STATE_HIDDEN) {
            age = g_2be538 - pblot->tagState;
        } else {
            age = pblot->field_0x64;
        }
        if (age < 2) return 0;
    }
    return 1;
}
}
