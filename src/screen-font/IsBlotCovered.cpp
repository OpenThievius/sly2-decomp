#include "dl.h"
#include "sw.h"
#include "sly2.h"
#include "blot.h"
extern SW B_003DD490;

// Whether a modal blot of a higher order covers this one.
s32 IsBlotCovered(BLOT *blot) {
    CListWalk walk(&B_003DD490.dlBlotModal);
    BLOT *modalBlot = (BLOT *)B_003DD490.dlBlotModal.head;
    if (modalBlot != 0) {
        s32 order = blot->order;
        do {
            if (order < modalBlot->order) {
                return 1;
            }
            modalBlot = (BLOT *)modalBlot->dleModal.next;
        } while (modalBlot != 0);
    }
    return 0;
}
