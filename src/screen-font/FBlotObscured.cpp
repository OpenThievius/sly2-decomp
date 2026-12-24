#include "dl.h"
#include "sw.h"
#include "sly2.h"
extern SW B_003DD490;

/* a blot in the modal list ((BLOTNODE *)B_003DD490.dlBlotModal.head): sort key at 0xA4, list link at 0xB4 */
struct BLOTNODE {
    u8 unknown_0x0[0xA4];
    s32 order;
    u8 unknown_0xA8[0xC];
    BLOTNODE *next;
};


s32 FBlotObscured(BLOTNODE *blot) {
    CListWalk walk(&B_003DD490.dlBlotModal);
    BLOTNODE *node = ((BLOTNODE *)B_003DD490.dlBlotModal.head);
    if (node != 0) {
        s32 key = blot->order;
        do {
            if (key < node->order) {
                return 1;
            }
            node = node->next;
        } while (node != 0);
    }
    return 0;
}
