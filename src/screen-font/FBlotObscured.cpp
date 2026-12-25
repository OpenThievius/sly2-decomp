#include "dl.h"
#include "sw.h"
#include "sly2.h"
extern SW B_003DD490;

/* a blot in the modal list: sort key at 0xA4, list link at 0xB4 */
struct BLOTNODE {
    u8 unknown_0x0[0xA4];
    s32 order;
    u8 unknown_0xA8[0xC];
    BLOTNODE *next;
};

// Whether a modal blot of a higher order covers this one.
s32 FBlotObscured(BLOTNODE *blot) {
    CListWalk walk(&B_003DD490.dlBlotModal);
    BLOTNODE *modalBlot = (BLOTNODE *)B_003DD490.dlBlotModal.head;
    if (modalBlot != 0) {
        s32 order = blot->order;
        do {
            if (order < modalBlot->order) {
                return 1;
            }
            modalBlot = modalBlot->next;
        } while (modalBlot != 0);
    }
    return 0;
}
