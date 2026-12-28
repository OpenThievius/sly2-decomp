#include "mcclient.h"
extern "C" {
int PollSema(int);
int SignalSema(int);
void SignalMemcardEnd(void *);
int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern MCCLIENT B_00450880;
extern int B_00450900[];
extern int B_00451E40[];
extern int D_002C8350;
extern int D_002C8354;
int sceMcFormat(int port, int slot) {
    if (B_00450880.server == 0) {
        return -0x64;
    }
    if (PollSema(D_002C8354) < 0) {
        return -0xC8;
    }
    B_00450900[1] = port;
    B_00450900[2] = slot;
    if (sceSifCallRpc(&B_00450880, 0x10, 1, B_00450900, 0x30, B_00451E40, 4, (void *)SignalMemcardEnd, 0) != 0) {
        SignalSema(D_002C8354);
        return -0x5B;
    }
    D_002C8350 = 0x10;
    return 0;
}
}
