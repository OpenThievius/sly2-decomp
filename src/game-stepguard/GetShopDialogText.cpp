#include "types.h"
#include "shopmenu.h"
#include "textid.h"
#include "sw.h"
extern "C" {
char *PchzStringFromId(SW *psw, int id);
char *strcpy(char *destination, const char *source);
extern SHOPMENU g_shopmenu;
extern SW g_sw;

void GetShopDialogText(char *pchz) {
    s32 sid;
    switch (g_shopmenu.dialogKind) {
    case MENUDIALOG_None: sid = 0xDE + TEXT_ID_SHIFT; break;
    case MENUDIALOG_Question: sid = 0xDF + TEXT_ID_SHIFT; break;
    case MENUDIALOG_Notice: sid = 0xE0 + TEXT_ID_SHIFT; break;
    default:
        *pchz = 0;
        return;
    }
    strcpy(pchz, PchzStringFromId(&g_sw, sid));
}
}
