#include "mcclient.h"
extern "C" {
int PollSema(int);
int SignalSema(int);
char *func_00233638(char *, const char *, int);
void func_0023B170(void *, int);
void SignalMemcardEnd(void *);
int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern MCCLIENT B_00450880;
extern MCCOMMAND B_00450930;
extern int B_00451E40[];
extern int D_002C8350;
extern int D_002C8354;
int sceMcGetDir(int port, int slot, const char *name, int offset, int maxEntries, void *table) {
    if (B_00450880.server == 0) {
        return -0x64;
    }
    if (PollSema(D_002C8354) < 0) {
        return -0xC8;
    }
    if (name == 0 || *name == 0) {
        SignalSema(D_002C8354);
        return -0xD2;
    }
    B_00450930.port = port;
    B_00450930.slot = slot;
    B_00450930.offset = offset;
    B_00450930.maxEntries = maxEntries;
    B_00450930.table = table;
    func_00233638(B_00450930.name, name, 0x3FF);
    B_00450930.name[0x3FF] = 0;
    if (maxEntries >= 0) {
        func_0023B170(table, maxEntries << 6);
    }
    if (sceSifCallRpc(&B_00450880, 0xD, 1, &B_00450930, 0x414, B_00451E40, 4, (void *)SignalMemcardEnd, 0) != 0) {
        SignalSema(D_002C8354);
        return -0x5B;
    }
    D_002C8350 = 0xD;
    return 0;
}
}
