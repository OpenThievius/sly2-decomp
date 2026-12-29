#include "pad.h"
extern PADPORT g_apadport[];
extern "C" {
int scePadSetButtonInfo(int port, int slot, int mode);
int scePadEnterPressMode(int port, int slot) {
    if (g_apadport[port].slot[slot].opened == 0) return 0;
    return scePadSetButtonInfo(port, slot, 0xFFF);
}
}
