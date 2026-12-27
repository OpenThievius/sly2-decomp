#include "jobmenu.h"
#include "sw.h"
extern "C" {
extern JOBMENU B_003DA3C0;
extern SW B_003DD490;
char *PchzStringFromId(SW *psw, int id);
char *strcpy(char *, char *);

/* the job list's tasks page: the text of the row's task */
void func_001DDF00(char *pchz, int irow) {
    if (irow < B_003DA3C0.cent) {
        strcpy(pchz, PchzStringFromId(&B_003DD490, B_003DA3C0.aent[irow].ptask->labelId));
    }
}
}
