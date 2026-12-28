#include "types.h"

struct Menu;
struct HudLabelBlot;
struct METER;
void InitMeter(struct METER *meter);
struct PAUSEMENU;
void func_001AE928(struct PAUSEMENU *pmenu);
struct LO;
void func_001A3020(struct LO **pplo);
struct MENU;
void Menu_PostLoad(struct MENU *menu);
void FindHudLabelBlot(struct HudLabelBlot *);
struct JOBMENU;
void JobMenu_PostLoad(struct JOBMENU *menu);
struct MEMCARDMENU;
void MemcardMenu_PostLoad(struct MEMCARDMENU *menu);
void Menu52D_PostLoad(struct MENU *menu);
extern s32 B_002E1E60;
extern struct MEMCARDMENU g_memcardmenu;
extern struct MENU g_busymenu;
extern struct METER B_003D9E80;
extern struct PAUSEMENU g_pausemenu;
extern struct HudLabelBlot g_hudlabel;
extern struct MENU g_gadgetmenu;
extern struct MENU g_shopmenu;
extern struct JOBMENU g_jobmenu;
extern struct MENU B_003DA4F0;
extern struct MENU g_titlemenu;

void ShutdownSplice__Fv(void *psplice) {
    InitMeter(&B_003D9E80);
    func_001AE928(&g_pausemenu);
    func_001A3020((struct LO **)&B_002E1E60);
    Menu_PostLoad(&g_gadgetmenu);
    Menu_PostLoad(&g_shopmenu);
    FindHudLabelBlot(&g_hudlabel);
    JobMenu_PostLoad(&g_jobmenu);
    MemcardMenu_PostLoad(&g_memcardmenu);
    Menu_PostLoad(&g_busymenu);
    Menu52D_PostLoad(&B_003DA4F0);
    Menu_PostLoad(&g_titlemenu);
}
