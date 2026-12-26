#include "types.h"
#include "shopmenu.h"
#include "textid.h"
extern "C" {
char *PchzStringFromId(void *, s32);
char *strcpy(char *, const char *);
extern SHOPMENU B_003DA150;
extern char B_003DD490[];

void func_001DCA30(char *arg0) {
    s32 stringId;
    switch (B_003DA150.dialogKind) {
    case -1: stringId = 0xDE + TEXT_ID_SHIFT; break;
    case 0: stringId = 0xDF + TEXT_ID_SHIFT; break;
    case 1: stringId = 0xE0 + TEXT_ID_SHIFT; break;
    default:
        *arg0 = 0;
        return;
    }
    strcpy(arg0, PchzStringFromId(B_003DD490, stringId));
}
}
