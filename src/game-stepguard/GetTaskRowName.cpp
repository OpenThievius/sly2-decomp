#include "jobmenu.h"
#include "sw.h"
extern "C" {
extern JOBMENU g_jobmenu;
extern SW g_sw;
char *PchzStringFromId(SW *psw, int id);
char *strcpy(char *destination, const char *source);

/* the job list's tasks page: the text of the row's task */
void GetTaskRowName(char *pchz, int irow) {
    if (irow < g_jobmenu.cent) {
        strcpy(pchz, PchzStringFromId(&g_sw, g_jobmenu.aent[irow].ptask->labelId));
    }
}
}
