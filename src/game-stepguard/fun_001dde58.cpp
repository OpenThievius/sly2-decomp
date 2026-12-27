#include "jobmenu.h"
#include "sw.h"

extern "C" {
char *PchzStringFromId(SW *psw, int id);
char *strcpy(char *destination, char *source);
extern JOBMENU B_003DA3C0;
extern SW B_003DD490;

void func_001DDE58(char *pchz) {
    if (B_003DA3C0.pjobSel != 0) {
        strcpy(pchz, PchzStringFromId(&B_003DD490, B_003DA3C0.pjobSel->field_0x6C));
    }
}
}
