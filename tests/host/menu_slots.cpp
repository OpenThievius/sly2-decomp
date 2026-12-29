// SPDX-License-Identifier: GPL-3.0-or-later
// Host test of the menus' host branches (tests/test_reports.py HostMenuTests). The branch of each constructor's source (between `#else` and `#endif`) replaces
// its marker below; the retail functions the slots forward to are stubs that record which one ran. Each menu is built on a zeroed buffer through its
// constructor and every slot of the compiler's vtable is called: it must reach the function retail's table holds at that index, with the object as `this`.
#include "types.h"
#include "menu.h"
#include "shopmenu.h"
#include "jobmenu.h"
#include "gadgetmenu.h"
#include "memcardmenu.h"
#include "pausemenu.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *last = "";
static void *lastThis = 0;
#define RAN(name, self) do { last = name; lastThis = (void *)(self); } while (0)

extern "C" {
void OnLoAdd__FP2LO(void) { RAN("OnLoAdd", 0); }
void func_00132B08(void) { RAN("func_00132B08", 0); }
void PostScriptMessage(void *p, unsigned, s32, int, void *, void *) { RAN("PostScriptMessage", p); }
void HandleLoMessage(struct LO *p, int, void *) { RAN("HandleLoMessage", p); }
CLASSINFO *PclassinfoBasic(void) { RAN("PclassinfoBasic", 0); return 0; }
void func_001D9878(void) { RAN("func_001D9878", 0); }
void func_001D98A8(void) { RAN("func_001D98A8", 0); }
void CGc_PushScreen(void *p) { RAN("CGc_PushScreen", p); }
void CGc_PopScreen(void *p) { RAN("CGc_PopScreen", p); }
void Menu_PostLoad(MENU *p) { RAN("Menu_PostLoad", p); }
void Menu_Reset(MENU *p) { RAN("Menu_Reset", p); }
void Menu_ResetState(MENU *m) { m->direction = -1; m->tDirection = 2.5f; }
MENU *Menu_Construct(MENU *m) { m->pframe = 0; m->psidebag = 0; m->oid = -1; return m; }
void Menu_Update(MENU *p) { RAN("Menu_Update", p); }
void BusyMenu_SetDir(MENU *p, s32) { RAN("BusyMenu_SetDir", p); }
void ShopMenu_Update(SHOPMENU *p) { RAN("ShopMenu_Update", p); }
void ShopMenu_Reset(MENU *p) { RAN("ShopMenu_Reset", p); }
void ShopMenu_SetDirection(SHOPMENU *p, int) { RAN("ShopMenu_SetDirection", p); }
void ShopMenu_InitPage(SHOPMENU *p) { p->mode = -1; }
void JobMenu_PostLoad(JOBMENU *p) { RAN("JobMenu_PostLoad", p); }
void JobMenu_Reset(MENU *p) { RAN("JobMenu_Reset", p); }
void JobMenu_SetDirection(JOBMENU *p, int) { RAN("JobMenu_SetDirection", p); }
void JobMenu_InitPage(JOBMENU *p) { p->page = -1; }
void Menu52D_PostLoad(MENU *p) { RAN("Menu52D_PostLoad", p); }
void GadgetMenu_Update(GADGETMENU *p) { RAN("GadgetMenu_Update", p); }
void PauseMenu_Update(PAUSEMENU *p) { RAN("PauseMenu_Update", p); }
void func_001AF388(void) { RAN("func_001AF388", 0); }
void PauseMenu_Freeze(PAUSEMENU *p, s32) { RAN("PauseMenu_Freeze", p); }
void PauseMenu_Show(PAUSEMENU *p) { RAN("PauseMenu_Show", p); }
void PauseMenu_Hide(PAUSEMENU *p) { RAN("PauseMenu_Hide", p); }
void TitleMenu_SetDirection(MENU *p, s32) { RAN("TitleMenu_SetDirection", p); }
void MemcardMenu_Update(MEMCARDMENU *p) { RAN("MemcardMenu_Update", p); }
void MemcardMenu_PostLoad(MEMCARDMENU *p) { RAN("MemcardMenu_PostLoad", p); }
void MemcardMenu_Reset(MENU *p) { RAN("MemcardMenu_Reset", p); }
void MemcardMenu_SetDir(MEMCARDMENU *p, s32) { RAN("MemcardMenu_SetDir", p); }
void GadgetMenu_Reset(MENU *p) { RAN("GadgetMenu_Reset", p); }
void GadgetMenu_InitPage(GADGETMENU *p) { p->page = -1; }
void Menu52D_SetDirection(MENU *p, int) { RAN("Menu52D_SetDirection", p); }
void BusyMenu_Update(MENU *p) { RAN("BusyMenu_Update", p); }
void TitleMenu_Update(MENU *p) { RAN("TitleMenu_Update", p); }
void JobMenu_Update(JOBMENU *p) { RAN("JobMenu_Update", p); }
void PostLoMessage(LO *p, int, void *) { RAN("PostLoMessage", p); }
}

//BRANCH busy
//BRANCH shop
//BRANCH job
//BRANCH menu52d
//BRANCH gadget
//BRANCH memcard
//BRANCH title
//BRANCH pause

static int bad = 0;

static void expect(MENU *m, const char *what, const char *name, void (*call)(MENU *))
{
    last = "";
    lastThis = (void *)1;
    call(m);
    int sameThis = lastThis == (void *)m || lastThis == 0;
    if (strcmp(last, name) || !sameThis) {
        printf("FAIL %s: slot ran %s (this %s)\n", what, last, sameThis ? "ok" : "wrong");
        bad++;
    }
}

#define SLOT(n, name, expr) do { last = ""; lastThis = (void *)1; (expr); int ok = lastThis == (void *)m || lastThis == 0; \
    if (strcmp(last, name) || !ok) { printf("FAIL %s slot %d: ran %s%s\n", label, n, last, ok ? "" : " with another this"); bad++; } } while (0)

static void check(const char *label, MENU *m, int oid, const char *update, const char *postload, const char *reset, const char *setdir)
{
    if (m->oid != oid || m->direction != -1 && m->direction != 0) { printf("FAIL %s: oid %#x direction %d\n", label, m->oid, m->direction); bad++; }
    SLOT(1, "OnLoAdd", m->OnAdd());
    SLOT(2, "func_00132B08", m->Slot2());
    SLOT(3, "PostScriptMessage", m->HandleSpliceEvent(1, 2, 3, 4, 5));
    SLOT(4, "PostLoMessage", m->PostMessage(1, 0));
    SLOT(5, "HandleLoMessage", m->HandleMessage(1, 0));
    SLOT(6, "PclassinfoBasic", m->Slot6());
    SLOT(7, update, m->Slot7());
    SLOT(8, "func_001D9878", m->Slot8());
    SLOT(9, "func_001D98A8", m->SetFocus(0, 0));
    SLOT(10, "CGc_PushScreen", m->Slot10());
    SLOT(11, "CGc_PopScreen", m->Slot11());
    SLOT(12, postload, m->Slot12());
    SLOT(13, reset, m->Slot13());
    if (setdir) SLOT(14, setdir, m->Slot14(7)); /* a slot retail leaves to assembly keeps MENU's trapping default: not called */
    printf("%s: checked\n", label);
}

static void checkPause(PAUSEMENU *m)
{
    const char *label = "pause";
    SLOT(1, "OnLoAdd", m->OnAdd());
    SLOT(2, "func_00132B08", m->Slot2());
    SLOT(3, "PostScriptMessage", m->HandleSpliceEvent(1, 2, 3, 4, 5));
    SLOT(4, "PostLoMessage", m->PostMessage(1, 0));
    SLOT(5, "HandleLoMessage", m->HandleMessage(1, 0));
    SLOT(6, "PclassinfoBasic", m->Slot6());
    SLOT(7, "PauseMenu_Update", m->Update());
    SLOT(8, "func_001AF388", m->Slot8());
    SLOT(9, "PauseMenu_Freeze", m->Freeze(1));
    SLOT(10, "PauseMenu_Show", m->Slot10());
    SLOT(11, "PauseMenu_Hide", m->Slot11());
    printf("pause: checked\n");
}

int main()
{
    check("busy", BusyMenu_Construct((MENU *)calloc(1, 4096)), 0x5D4, "BusyMenu_Update", "Menu_PostLoad", "Menu_Reset", "BusyMenu_SetDir");
    SHOPMENU *shop = (SHOPMENU *)ShopMenu_Construct((MENU *)calloc(1, 4096));
    if (shop->mode != -1) { printf("FAIL shop: InitPage did not run\n"); bad++; }
    check("shop", shop, 0x378, "ShopMenu_Update", "Menu_PostLoad", "ShopMenu_Reset", "ShopMenu_SetDirection");
    JOBMENU *job = (JOBMENU *)JobMenu_Construct((MENU *)calloc(1, 4096));
    if (job->page != -1) { printf("FAIL job: InitPage did not run\n"); bad++; }
    check("job", job, 0x4E0, "JobMenu_Update", "JobMenu_PostLoad", "JobMenu_Reset", "JobMenu_SetDirection");
    check("menu52d", Menu52D_Construct((MENU *)calloc(1, 4096)), 0x52D, "Menu_Update", "Menu52D_PostLoad", "Menu_Reset", "Menu52D_SetDirection");
    GADGETMENU *gadget = (GADGETMENU *)GadgetMenu_Construct((MENU *)calloc(1, 4096));
    if (gadget->page != -1) { printf("FAIL gadget: InitPage did not run\n"); bad++; }
    check("gadget", gadget, -1, "GadgetMenu_Update", "Menu_PostLoad", "GadgetMenu_Reset", 0);
    MEMCARDMENU *card = (MEMCARDMENU *)MemcardMenu_Construct((MENU *)calloc(1, 4096));
    if (card->state != -1) { printf("FAIL memcard: state not set\n"); bad++; }
    check("memcard", card, 0x52C, "MemcardMenu_Update", "MemcardMenu_PostLoad", "MemcardMenu_Reset", "MemcardMenu_SetDir");
    check("title", TitleMenu_Construct((MENU *)calloc(1, 4096)), 0x5D2, "TitleMenu_Update", "Menu_PostLoad", "Menu_Reset", "TitleMenu_SetDirection");
    PAUSEMENU *pause = new (calloc(1, 4096)) PAUSEMENUHOST;
    checkPause(pause);
    printf(bad ? "%d FAILED\n" : "all menus dispatch\n", bad);
    return bad != 0;
}
