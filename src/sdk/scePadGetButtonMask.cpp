#include "pad.h"
extern PADPORT B_004505D0[];
extern "C" {
PADFRAME *func_00243270(s32 port, s32 slot);
int scePadGetButtonMask(int port, int slot) {
    int result;
    if (B_004505D0[port].slot[slot].opened == 0) return 0;
    unsigned char *pad = (unsigned char *)func_00243270(port, slot);
    if (pad[0x72] != 1) { result = 0; goto done; }
    if (pad[0x64] < 2) { result = 0; goto done; }
    if (pad[0x66] < 2) { result = 0; goto done; }
    { result = (int)(pad[0x79] + ((s64)pad[0x7A] << 8) + ((s64)pad[0x7B] << 16) + ((s64)pad[0x7C] << 24)); goto done; }
done:
    return result;
}
}
