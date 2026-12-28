#include "pad.h"
extern PADPORT B_004505D0[];
extern "C" {
int scePadSetButtonInfo(int port, int slot, int mode);
int scePadEnterPressMode(int port, int slot) {
    if (B_004505D0[port].slot[slot].opened == 0) return 0;
    return scePadSetButtonInfo(port, slot, 0xFFF);
}
}
