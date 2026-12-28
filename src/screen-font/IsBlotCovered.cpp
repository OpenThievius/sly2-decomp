#include "dl.h"
#include "sw.h"
#include "sly2.h"
#include "blot.h"
extern SW B_003DD490;

// Whether a modal blot of a higher order covers this one.
extern "C" s32 IsBlotCovered(BLOT *blot) {
    CListWalk walk(&B_003DD490.dlBlotModal);
    BLOT *modalBlot = (BLOT *)B_003DD490.dlBlotModal.head;
    for (; modalBlot != 0; modalBlot = (BLOT *)modalBlot->dleModal.next) {
        if (blot->order < modalBlot->order) {
            return 1;
        }
    }
    return 0;
}
