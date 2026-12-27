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
void func_001DD690(struct MENU *menu);
extern s32 B_002E1E60;
extern struct MEMCARDMENU B_002E6550;
extern struct MENU B_002E65A0;
extern struct METER B_003D9E80;
extern struct PAUSEMENU B_003D9ED0;
extern struct HudLabelBlot B_003DA0C0;
extern struct MENU B_003DA0F0;
extern struct MENU B_003DA150;
extern struct JOBMENU B_003DA3C0;
extern struct MENU B_003DA4F0;
extern struct MENU B_003DA530;

void ShutdownSplice__Fv(void *psplice) {
    InitMeter(&B_003D9E80);
    func_001AE928(&B_003D9ED0);
    func_001A3020((struct LO **)&B_002E1E60);
    Menu_PostLoad(&B_003DA0F0);
    Menu_PostLoad(&B_003DA150);
    FindHudLabelBlot(&B_003DA0C0);
    JobMenu_PostLoad(&B_003DA3C0);
    MemcardMenu_PostLoad(&B_002E6550);
    Menu_PostLoad(&B_002E65A0);
    func_001DD690(&B_003DA4F0);
    Menu_PostLoad(&B_003DA530);
}
