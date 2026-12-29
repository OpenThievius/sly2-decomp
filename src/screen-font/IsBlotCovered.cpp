#include "dl.h"
#include "sw.h"
#include "sly2.h"
#include "blot.h"
extern SW g_sw;

// Whether a modal blot of a higher order covers this one.
extern "C" s32 IsBlotCovered(BLOT *blot) {
    CListWalk walk(&g_sw.dlBlotModal);
    BLOT *modalBlot = (BLOT *)g_sw.dlBlotModal.head;
    for (; modalBlot != 0; modalBlot = (BLOT *)modalBlot->dleModal.next) {
        if (blot->order < modalBlot->order) {
            return 1;
        }
    }
    return 0;
}
