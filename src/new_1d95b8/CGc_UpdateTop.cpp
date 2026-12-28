#include "sly2.h"
#include "menu.h"
#include "joy.h"
/* the list of open menus (CGc_PushScreen), its first word the top one, and the menu that has the focus */
struct CGC { MENU *pmenuTop; u8 unknown_0x4[8]; MENU *pmenuFocus; };
extern JOY B_002DFC00;
/* Moves the focus and the controller to the menu on top of the list. */
extern "C" void CGc_UpdateTop(CGC *pgc)
{
    MENU *pmenuNew = pgc->pmenuTop;
    if (pmenuNew == pgc->pmenuFocus)
        return;
    if (pgc->pmenuFocus) {
        pgc->pmenuFocus->pjoy = 0;
        pgc->pmenuFocus->SetFocus(0, pmenuNew);
    }
    MENU *pmenuOld = pgc->pmenuFocus;
    pgc->pmenuFocus = pmenuNew;
    if (pmenuNew) {
        pmenuNew->pjoy = &B_002DFC00;
        pmenuNew->SetFocus(1, pmenuOld);
    }
}
