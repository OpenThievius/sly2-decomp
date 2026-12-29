#include "sw.h"
extern "C" {
char *PchzStringFromId(SW *, s32);
char *strcpy(char *, const char *);
extern SW g_sw;

struct T211348 {
    u8 unknown_0x0[0xCC];
    s32 ids[4];
};

void BindTextBlotString(char *pchzDest, s32 iid, T211348 *arg2) {
    strcpy(pchzDest, PchzStringFromId(&g_sw, arg2->ids[iid]));
}

}
