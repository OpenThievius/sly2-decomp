// SPDX-License-Identifier: GPL-3.0-or-later
// Host test of the FADE factory's host branch (tests/test_reports.py HostLoSlotsTests): func_00112970 builds a FADE with the compiler's vtable and each slot
// must reach the function retail's table D_002CF058 holds at that index, with the object as `this`. The retail functions are stubs that record which ran.
#include "types.h"
#include "lo.h"
struct MATRIX4;
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *last = "";
static void *lastThis = 0;
#define RAN(name, self) do { last = name; lastThis = (void *)(self); } while (0)
#define STUB(ret, name, ...) extern "C" ret name(void *self, ##__VA_ARGS__)

extern "C" void *__builtin_new(unsigned int size) { return malloc(size); }
STUB(void, OnLoAdd__FP2LO) { RAN("OnLoAdd__FP2LO", self); }
STUB(void, func_00132B08) { RAN("func_00132B08", self); }
STUB(void, HandleLoSpliceEvent, int, int, int, sptr, sptr) { RAN("HandleLoSpliceEvent", self); }
STUB(void, PostLoMessage, int, void *) { RAN("PostLoMessage", self); }
STUB(void, HandleLoMessage, int, void *) { RAN("HandleLoMessage", self); }
STUB(CLASSINFO *, func_00114150) { RAN("func_00114150", self); return 0; }
STUB(void, InitFade) { RAN("InitFade", self); }
STUB(void, AddLo) { RAN("AddLo", self); }
STUB(void, RemoveLo) { RAN("RemoveLo", self); }
STUB(void, SetLoParent, void *, void *, int) { RAN("SetLoParent", self); }
STUB(void, AddLoHierarchy) { RAN("AddLoHierarchy", self); }
STUB(void, RemoveLoHierarchy) { RAN("RemoveLoHierarchy", self); }
STUB(void, func_001A5B80, void *, void *) { RAN("func_001A5B80", self); }
STUB(void, LoadLoFromBrx, void *) { RAN("LoadLoFromBrx", self); }
STUB(void, PostLoLoad) { RAN("PostLoLoad", self); }
STUB(void, UpdateFade) { RAN("UpdateFade", self); }
STUB(void, func_001A5E80) { RAN("func_001A5E80", self); }
STUB(void, func_0022FBD8) { RAN("func_0022FBD8", self); }
STUB(void, DrawFade) { RAN("DrawFade", self); }
STUB(void, func_001A5EE0, void *, float, float, void *) { RAN("func_001A5EE0", self); }
STUB(void, func_001A6E80, int) { RAN("func_001A6E80", self); }
STUB(void, RemoveAloHierarchy) { RAN("RemoveAloHierarchy", self); }
STUB(void, func_001A6178) { RAN("func_001A6178", self); }
STUB(void, func_00210330) { RAN("func_00210330", self); }
STUB(void, LO_SetCloneId, u32, int) { RAN("LO_SetCloneId", self); }
STUB(void, func_001CB4E0, void *) { RAN("func_001CB4E0", self); }
STUB(void, func_001CB5C8, void *) { RAN("func_001CB5C8", self); }
STUB(int, CReturnZeroLo, LO ***) { RAN("CReturnZeroLo", self); return 0; }
STUB(void, func_001A6110, QW) { RAN("func_001A6110", self); }
STUB(void, func_001A6118, void *) { RAN("func_001A6118", self); }
STUB(MATRIX4 *, LO_PmatWorld) { RAN("LO_PmatWorld", self); return 0; }
STUB(void *, func_001A6B30, void *) { RAN("func_001A6B30", self); return 0; }
STUB(QW, func_001A6120) { RAN("func_001A6120", self); return 0; }
STUB(QW, func_001A6138) { RAN("func_001A6138", self); return 0; }
STUB(void, func_001A6130, QW) { RAN("func_001A6130", self); }
STUB(void, func_001A6148, QW) { RAN("func_001A6148", self); }
STUB(void, bevy_world_loads_b5_apply_xform, void *) { RAN("bevy_world_loads_b5_apply_xform", self); }
STUB(void, SetLoPosMatFromLo, void *) { RAN("SetLoPosMatFromLo", self); }
STUB(void, SetLoPosMatFromXf) { RAN("SetLoPosMatFromXf", self); }
STUB(void, CloneLoVirtual, void *) { RAN("CloneLoVirtual", self); }
STUB(void, CLo_Clone, void *) { RAN("CLo_Clone", self); }
STUB(void, func_001A6C48, float) { RAN("func_001A6C48", self); }
STUB(unsigned, FReturnFalseLo, int) { RAN("FReturnFalseLo", self); return 0; }
STUB(void, func_001A6EF0, int) { RAN("func_001A6EF0", self); }
STUB(void, func_001A6EF8, int) { RAN("func_001A6EF8", self); }
STUB(void, func_001A6DC0, int) { RAN("func_001A6DC0", self); }
STUB(void, SetLoGrfField, u32) { RAN("SetLoGrfField", self); }
STUB(void, ClearLoGrfField, u32) { RAN("ClearLoGrfField", self); }
// the four slots the LO's own table fills differently (not FADE's): present so lohost.h's declarations link
STUB(CLASSINFO *, func_00113A30) { RAN("func_00113A30", self); return 0; }
STUB(void, InitLo) { RAN("InitLo", self); }
STUB(void, UpdateLo) { RAN("UpdateLo", self); }
STUB(void, func_001A5ED8) { RAN("func_001A5ED8", self); }

#include "../../src/new_100008/fun_00112970.cpp"

static int bad = 0;
#define SLOT(n, name, expr) do { last = ""; lastThis = (void *)1; (expr); \
    if (strcmp(last, name) || lastThis != (void *)lo) { printf("FAIL slot %d: ran %s%s\n", n, last, lastThis == (void *)lo ? "" : " with another this"); bad++; } } while (0)

int main()
{
    LO *lo = (LO *)func_00112970();
    QW vec = 0;
    LO **children;
    SLOT(1, "OnLoAdd__FP2LO", lo->OnAdd());
    SLOT(2, "func_00132B08", lo->Slot2());
    SLOT(3, "HandleLoSpliceEvent", lo->HandleSpliceEvent(1, 2, 3, 4, 5));
    SLOT(4, "PostLoMessage", lo->PostMessage(1, 0));
    SLOT(5, "HandleLoMessage", lo->HandleMessage(1, 0));
    SLOT(6, "func_00114150", lo->Slot6());
    SLOT(7, "InitFade", lo->Init());
    SLOT(8, "AddLo", lo->Add());
    SLOT(9, "RemoveLo", lo->Remove());
    SLOT(10, "SetLoParent", lo->SetParent(0, 0, 1));
    SLOT(11, "AddLoHierarchy", lo->AddHierarchy());
    SLOT(12, "RemoveLoHierarchy", lo->RemoveHierarchy());
    SLOT(13, "func_001A5B80", lo->Slot13(0, 0));
    SLOT(14, "LoadLoFromBrx", lo->LoadFromBrx(0));
    SLOT(15, "PostLoLoad", lo->PostLoad());
    SLOT(16, "UpdateFade", lo->Update());
    SLOT(17, "func_001A5E80", lo->ProjectTransform());
    SLOT(18, "func_0022FBD8", lo->UpdateXfWorldHierarchy());
    SLOT(19, "DrawFade", lo->Slot19());
    SLOT(20, "func_001A5EE0", lo->Slot20(0, 0.0f, 0.0f, 0));
    SLOT(21, "func_001A6E80", lo->Slot21(1));
    SLOT(22, "RemoveAloHierarchy", lo->RemoveAloHierarchy());
    SLOT(23, "func_001A6178", lo->Slot23());
    SLOT(24, "func_00210330", lo->Slot24());
    SLOT(25, "LO_SetCloneId", lo->SetCloneId(1, 1));
    SLOT(26, "func_001CB4E0", lo->Slot26(0));
    SLOT(27, "func_001CB5C8", lo->Slot27(0));
    SLOT(28, "CReturnZeroLo", lo->CReturnZero(&children));
    SLOT(29, "func_001A6110", lo->TranslateToPos(vec));
    SLOT(30, "func_001A6118", lo->Slot30(0));
    SLOT(31, "LO_PmatWorld", lo->PmatWorld());
    SLOT(32, "func_001A6B30", lo->Slot32(0));
    SLOT(33, "func_001A6120", lo->GetVelocityVec());
    SLOT(34, "func_001A6138", lo->Slot34());
    SLOT(35, "func_001A6130", lo->Slot35(vec));
    SLOT(36, "func_001A6148", lo->Slot36(vec));
    SLOT(37, "bevy_world_loads_b5_apply_xform", lo->Slot37(0));
    SLOT(38, "SetLoPosMatFromLo", lo->SetPosMatFromLo(0));
    SLOT(39, "SetLoPosMatFromXf", lo->SetPosMatFromXf(0));
    SLOT(40, "CloneLoVirtual", lo->CloneVirtual(0));
    SLOT(41, "CLo_Clone", lo->Slot41(0));
    SLOT(42, "func_001A6C48", lo->Slot42(1.0f));
    SLOT(43, "FReturnFalseLo", lo->FReturnFalse(0));
    SLOT(44, "func_001A6EF0", lo->Slot44(0));
    SLOT(45, "func_001A6EF8", lo->Slot45(0));
    SLOT(46, "func_001A6DC0", lo->Slot46(0));
    SLOT(47, "SetLoGrfField", lo->SetGrfField(1));
    SLOT(48, "ClearLoGrfField", lo->ClearGrfField(1));
    if (bad) return 1;
    printf("fade dispatches all 48 slots\n");
    return 0;
}
