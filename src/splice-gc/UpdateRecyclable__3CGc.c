#include "types.h"

struct Menu;
void func_001574A0(void *);
void func_001D9878(struct Menu *);
extern s32 g_gifsFrame;
extern struct Menu B_003D9E80;
extern struct Menu g_gadgetmenu;
extern struct Menu g_shopmenu;
extern s32 g_2dea28;

void UpdateRecyclable__3CGc(struct CGc *pgc) {
    func_001D9878(&B_003D9E80);
    func_001D9878(&g_gadgetmenu);
    func_001D9878(&g_shopmenu);
    func_001574A0(&g_gifsFrame);
    func_001574A0(&g_2dea28);
}
