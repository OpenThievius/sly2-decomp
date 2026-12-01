// SPDX-License-Identifier: GPL-3.0-or-later
// Host test of BusyMenu's host branch (tests/test_tools.py HostMenuTests): the branch of src/memcard-memory/memcard_memory_1accc8.cpp between
// `#else` and `#endif` replaces the marker below; the retail functions its slots forward to are stubs that record which one ran.
#include "types.h"
#include "menu.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static const char *last = "";
static void *lastThis = 0;
extern "C" {
void OnLoAdd__FP2LO(void) { last = "OnLoAdd"; }
void func_00132B08(void) { last = "func_00132B08"; }
void PostScriptMessage(void *p, unsigned, s32, int, void *, void *) { last = "PostScriptMessage"; lastThis = p; }
void HandleLoMessage(void) { last = "HandleLoMessage"; }
CLASSINFO *func_00113A10(void) { last = "func_00113A10"; return 0; }
void func_001D9878(void) { last = "func_001D9878"; }
void func_001D98A8(void) { last = "func_001D98A8"; }
void CGc_PushScreen(void *p) { last = "CGc_PushScreen"; lastThis = p; }
void CGc_PopScreen(void *p) { last = "CGc_PopScreen"; lastThis = p; }
void Menu_PostLoad(MENU *p) { last = "Menu_PostLoad"; lastThis = p; }
void BusyMenu_SetDir(MENU *p, s32 d) { last = d == 7 ? "BusyMenu_SetDir(7)" : "BusyMenu_SetDir(?)"; lastThis = p; }
void Menu_ResetState(MENU *m) { m->direction = -1; m->tDirection = 2.5f; }
MENU *Menu_Construct(MENU *m) { m->pframe = 0; m->psidebag = 0; m->oid = -1; return m; }
}
void PostLoMessage(LO *p, int, void *) { last = "PostLoMessage"; lastThis = p; }
void Menu_Reset(MENU *p) { last = "Menu_Reset"; lastThis = p; }
void BusyMenu_Update(MENU *p) { last = "BusyMenu_Update"; lastThis = p; }
//HOST_BRANCH

#define CHECK(call, name) do { last = ""; lastThis = 0; call; if (strcmp(last, name) || lastThis == 0 && 0) { printf("FAIL %s -> %s\n", name, last); bad++; } else printf("ok   %s\n", name); } while (0)
int main() {
    int bad = 0;
    void *storage = calloc(1, 4096);
    MENU *m = BusyMenu_Construct((MENU *)storage);
    printf("sizeof(MENU)=%zu oid=%#x direction=%d tDirection=%g\n", sizeof(MENU), m->oid, m->direction, m->tDirection);
    if (m->oid != 0x5D4 || m->direction != -1) { printf("FAIL fields\n"); bad++; }
    CHECK(m->OnAdd(), "OnLoAdd");
    CHECK(m->Slot2(), "func_00132B08");
    CHECK(m->HandleSpliceEvent(1, 2, 3, 4, 5), "PostScriptMessage");
    CHECK(m->PostMessage(1, 0), "PostLoMessage");
    CHECK(m->HandleMessage(1, 0), "HandleLoMessage");
    CHECK(m->Slot6(), "func_00113A10");
    CHECK(m->Slot7(), "BusyMenu_Update");
    if (lastThis != (void *)m) { printf("FAIL this\n"); bad++; }
    CHECK(m->Slot8(), "func_001D9878");
    CHECK(m->Slot9(), "func_001D98A8");
    CHECK(m->Slot10(), "CGc_PushScreen");
    if (lastThis != (void *)m) { printf("FAIL push this\n"); bad++; }
    CHECK(m->Slot11(), "CGc_PopScreen");
    CHECK(m->Slot12(), "Menu_PostLoad");
    CHECK(m->Slot13(), "Menu_Reset");
    CHECK(m->Slot14(7), "BusyMenu_SetDir(7)");
    printf(bad ? "%d FAILED\n" : "all slots dispatch\n", bad);
    return bad != 0;
}
