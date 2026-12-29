// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"

struct LINKEDNODE {
    u8 unknown_0x0[0xC];
    int flags;
    LINKEDNODE *next;
};
struct LINKEDSOURCE {
    int present;
    LINKEDNODE *first;
};
extern "C" void *RefOpBitwiseOr(char *out, int unused, LINKEDSOURCE *source)
{
    int flags = 0;
    LINKEDNODE *node = 0;
    if (source->present != 0) {
        node = source->first;
    }
    if (node != 0) {
        do {
            flags |= node->flags;
            node = node->next;
        } while (node != 0);
    }
    ((int *)out)[1] = flags;
    ((int *)out)[0] = 0x15;
    return out;
}
