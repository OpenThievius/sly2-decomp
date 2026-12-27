#include "sw.h"
extern "C" {
char *PchzStringFromId(SW *, s32);
char *strcpy(char *, const char *);
extern SW B_003DD490;

struct T211348 {
    u8 unknown_0x0[0xCC];
    s32 ids[4];
};

void func_00211348(char *pchzDest, s32 iid, T211348 *arg2) {
    strcpy(pchzDest, PchzStringFromId(&B_003DD490, arg2->ids[iid]));
}

}
