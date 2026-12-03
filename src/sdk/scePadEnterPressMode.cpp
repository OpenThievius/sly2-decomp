#include "pad.h"
extern PADPORT B_004505D0[];
extern "C" {
int func_00243AC0(int port, int slot, int mode);
int scePadEnterPressMode(int port, int slot) {
    if (B_004505D0[port].slot[slot].opened == 0) return 0;
    return func_00243AC0(port, slot, 0xFFF);
}
}
