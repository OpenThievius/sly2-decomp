#include "jobmenu.h"
#include "sw.h"
extern "C" {
extern JOBMENU g_jobmenu;
extern SW g_sw;
char *PchzStringFromId(SW *psw, int id);
char *strcpy(char *destination, const char *source);

/* the job list's jobs page: the name of the row's job */
void GetJobRowName(char *pchz, int irow) {
    if (irow < g_jobmenu.cent) {
        strcpy(pchz, PchzStringFromId(&g_sw, g_jobmenu.aent[irow].pjob->field_0x6C));
    }
}
}
