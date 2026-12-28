#include "sw.h"
#include "blot.h"
#include "po_screen_api.h"
extern SW g_sw;
extern "C" {
extern s32 g_2be538;
s32 FBlotListQuiet(void) {
    s32 age;
    for (BLOTSTREAM *pstream = (BLOTSTREAM *)g_sw.slStream.pvFirst; pstream != 0; pstream = pstream->pnext) {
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
