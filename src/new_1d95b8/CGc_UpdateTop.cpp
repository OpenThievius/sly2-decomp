#include "sly2.h"
#include "menu.h"
#include "joy.h"
/* the list of open menus (CGc_PushScreen), its first word the top one, and the menu that had the focus */
struct CGC { MENU *pnew; u8 unknown_0x4[8]; MENU *ptop; };
extern JOY B_002DFC00;
void CGc_UpdateTop(CGC *g)
{
    MENU *pnew = g->pnew;
    if (pnew == g->ptop)
        return;
    if (g->ptop) {
        g->ptop->pjoy = 0;
        g->ptop->SetFocus(0, pnew);
    }
    MENU *pold = g->ptop;
    g->ptop = pnew;
    if (pnew) {
        pnew->pjoy = &B_002DFC00;
        pnew->SetFocus(1, pold);
    }
}
