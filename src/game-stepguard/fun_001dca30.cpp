#include "types.h"
#include "shopmenu.h"
#include "textid.h"
#include "sw.h"
extern "C" {
char *PchzStringFromId(SW *psw, int id);
char *strcpy(char *destination, char *source);
extern SHOPMENU B_003DA150;
extern SW B_003DD490;

void func_001DCA30(char *pchz) {
    s32 sid;
    switch (B_003DA150.dialogKind) {
    case MENUDIALOG_None: sid = 0xDE + TEXT_ID_SHIFT; break;
    case MENUDIALOG_Question: sid = 0xDF + TEXT_ID_SHIFT; break;
    case MENUDIALOG_Notice: sid = 0xE0 + TEXT_ID_SHIFT; break;
    default:
        *pchz = 0;
        return;
    }
    strcpy(pchz, PchzStringFromId(&B_003DD490, sid));
}
}
