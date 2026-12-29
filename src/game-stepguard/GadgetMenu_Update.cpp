#include "gadgetmenu.h"
#include "textid.h"
#include "joy.h"
#include "sw.h"
#include "jt.h"
struct AMB;

extern "C" void SetEmitterUnpositioned(AMB *pamb, LO *palo);
extern "C" {
extern int g_agrfbtnGadgetSlot[];
extern SW g_sw;
struct MENU;
void Menu_Update(MENU *menu);
int FJoyButtonPressed(JOY *, int);
struct PO;
PO *PpoSwFocusBase(SW *psw);
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
void GadgetMenu_SetPage(GADGETMENU *, int);
struct MENU;
void Menu_UpdateStick(MENU *pthis);
struct MENU;
void Menu_SetDialog(MENU *self, int kind, int arg);
AMB *NewEmitter(int);
void EquipJtGadget(JT *jt, unsigned slot, int gadget);
void GadgetMenu_Update(GADGETMENU *menu)
{
    Menu_Update(menu);
    if (menu->pblot == 0 || menu->page == -1 || menu->pjoy == 0)
        return;
    if (menu->dialogKind != MENUDIALOG_Question && FJoyButtonPressed(menu->pjoy, JOYBTN_Triangle)) {
        GadgetMenu_SetPage(menu, -1);
        return;
    }
    void *pjt = PpoSwFocusBase(&g_sw);
    if (pjt == 0 || FIsBasicDerivedFrom((BASIC *)pjt, CID_JT) == 0) {
        GadgetMenu_SetPage(menu, -1);
        return;
    }
    Menu_UpdateStick(menu);
    if (FJoyButtonPressed(menu->pjoy, JOYBTN_R1 | JOYBTN_Circle | JOYBTN_Cross | JOYBTN_Square | JOYBTN_Select | JOYBTN_L3 | JOYBTN_R3)) {
        GADGETMENUENTRY *pgme = GadgetMenu_PgmeFind(menu, menu->gadget);
        if (pgme == 0 || (pgme->flags & GADGETMENUFLAG_Equippable) == 0)
            Menu_SetDialog(menu, MENUDIALOG_Notice, 0xE2 + TEXT_ID_SHIFT);
        else
            Menu_SetDialog(menu, MENUDIALOG_Notice, 0x31);
    }
    for (int islot = 0; islot < 3; islot++) {
        if (FJoyButtonPressed(menu->pjoy, g_agrfbtnGadgetSlot[islot]) != 0) {
            GADGETMENUENTRY *pgme = GadgetMenu_PgmeFind(menu, menu->gadget);
            if (pgme == 0 || (pgme->flags & GADGETMENUFLAG_Acquired) == 0) {
                Menu_SetDialog(menu, MENUDIALOG_Notice, 0x32);
            } else if ((pgme->flags & GADGETMENUFLAG_Equippable) == 0) {
                Menu_SetDialog(menu, MENUDIALOG_Notice, 0x33);
            } else {
                SetEmitterUnpositioned(NewEmitter(MENUSFX_Equip), 0);
                EquipJtGadget((JT *)pjt, islot, menu->gadget);
            }
        }
    }
}
}
