#include "types.h"
extern "C" {
struct Block_44E300 { Block_44E300 *next; u8 unknown_0x4[0xC]; };
extern Block_44E300 g_aalarmcall[64];
extern Block_44E300 *g_palarmcallFree;
s32 InitAlarmCallPool(void) {
    g_palarmcallFree = g_aalarmcall;
    for (s32 i = 0x3F; i >= 0; i--) {
        g_aalarmcall[i].next = &g_aalarmcall[i + 1];
    }
    g_aalarmcall[0x3F].next = 0;
    return 0;
}
}
