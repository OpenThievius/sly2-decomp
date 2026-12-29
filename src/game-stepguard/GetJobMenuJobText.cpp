#include "jobmenu.h"
#include "sw.h"

extern "C" {
char *PchzStringFromId(SW *psw, int id);
char *strcpy(char *destination, const char *source);
extern JOBMENU g_jobmenu;
extern SW g_sw;

void GetJobMenuJobText(char *pchz) {
    if (g_jobmenu.pjobSel != 0) {
        strcpy(pchz, PchzStringFromId(&g_sw, g_jobmenu.pjobSel->field_0x70));
    }
}
}
