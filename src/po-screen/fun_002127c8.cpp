#include "sw.h"
#include "types.h"
extern SW B_003DD490;
#define NULL 0
struct Inner_2127C8 { u8 unknown_0x0[0x58]; s32 state; s32 pad2; s32 start; s32 value; };
struct Node_2127C8 { u8 unknown_0x0[0x40]; Inner_2127C8 *inner; u8 unknown_0x44[0x8]; Node_2127C8 *next; };
extern "C" {
extern s32 g_2be538;
s32 func_002127C8(void) {
    Node_2127C8 *node;
    s32 value;
    for (node = ((Node_2127C8 *)B_003DD490.slStream.pvFirst); node != 0; node = node->next) {
        Inner_2127C8 *inner = node->inner;
        if (inner->state == 0) continue;
        if (inner->state == 1) {
            value = g_2be538 - inner->start;
        } else {
            value = inner->value;
        }
        if (value < 2) return 0;
    }
    return 1;
}
}
