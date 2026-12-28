#include "types.h"
struct PadSlot_4505D0 { u8 unknown_0x0[0x10]; int opened; u8 unknown_0x14[0x8]; };
struct PadPort_4505D0 { PadSlot_4505D0 slots[4]; };
extern PadPort_4505D0 B_004505D0[];
extern "C" {
int scePadGetButtonMask(int port, int slot);
int scePadInfoPressMode(int port, int slot) {
    if (B_004505D0[port].slots[slot].opened == 0) return 0;
    return scePadGetButtonMask(port, slot) == 0x3FFFF;
}
}
