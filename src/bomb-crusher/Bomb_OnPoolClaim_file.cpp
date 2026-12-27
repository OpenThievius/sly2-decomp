// SPDX-License-Identifier: GPL-3.0-or-later
// Retail 0X13BB80-0X13BDF0: one source file, its end from the constructor list (config/us/whole_files.tsv).
// BOMB's pool claim, intersection filter and owner.
#include "splicesizes.h"
#include "bomb.h"


extern "C" void InferExpl(BOMB *, BOMB *);

extern "C" s32 SetSoCnstrForce(BOMB *, s32);

extern "C" s32 SetSoCnstrTorque(BOMB *, s32);

extern "C" void SetSoNoXpsAll(BOMB *, s32);

extern "C" s32 func_001A58D0(BOMB *, s32, s32);

extern "C" void func_001CB518();

extern "C" void Bomb_OnPoolClaim(BOMB *bomb) {
    func_001CB518();
    bomb->field_0x174 = 0;
    bomb->tDetonate = 3.4028235e38f;
    InferExpl(bomb, bomb);
    SetSoCnstrForce(bomb, 0);
    SetSoCnstrTorque(bomb, 0);
    SetSoNoXpsAll(bomb, 0);
    bomb->field_0x1E8 = 0;
    func_001A58D0(bomb, 0, 0xF);
}

extern "C" s32 FIgnoreSoIntersection();

extern "C" s32 IMax(s32, s32);

extern "C" s32 FIgnoreBombIntersection(BOMB *bomb, BOMB *other) {
    s32 result = FIgnoreSoIntersection();
    BOMB *owner = bomb->pbombOwner;
    if (*(s32 *)other->prootEntry == *(s32 *)owner->prootEntry) {
        result = IMax(result, 1);
    }
    return result;
}


void RecalcSwOxfFilterForObject(s32 *, BOMB *);

extern s32 B_003DD490;

void InferExpl(BOMB *bomb, BOMB *owner) {
    if (owner != bomb->pbombOwner) {
        bomb->pbombOwner = owner;
        RecalcSwOxfFilterForObject(&B_003DD490, bomb);
    }
}

s32 *CreateSlotheapSwAlign(s32 *, s32, s32, s32);

extern s32 B_002DD2E0;

extern s32 B_002DD2E4;

extern s32 B_002DD2E8;

extern s32 B_002DD2EC;

extern s32 B_002DD2F0;

extern s32 B_002DD2F4;

extern s32 B_004520A8;

extern s32 B_004520D0;

extern s32 B_004520F8;

extern s32 B_00452120;

extern s32 B_00452148;

extern s32 B_00452170;

void bomb__static_initialization_and_destruction_0(s32 initialize, s32 priority) {
    if ((priority == 0xFFFF) && (initialize != 0)) {
        if (++B_002DD2E0 == 1) {
            CreateSlotheapSwAlign(&B_004520A8, PAIR_SIZE, 0x2000, 0x10);
        }
        if (++B_002DD2E4 == 1) {
            CreateSlotheapSwAlign(&B_004520D0, VARB_SIZE, 0x800, 0x10);
        }
        if (++B_002DD2E8 == 1) {
            CreateSlotheapSwAlign(&B_004520F8, FRAME_SIZE, 0x200, 0x10);
        }
        if (++B_002DD2EC == 1) {
            CreateSlotheapSwAlign(&B_00452120, PROC_SIZE, 0x800, 0x10);
        }
        if (++B_002DD2F0 == 1) {
            CreateSlotheapSwAlign(&B_00452148, SIDEBAG_SIZE, 0xC8, 0x10);
        }
        if (++B_002DD2F4 == 1) {
            CreateSlotheapSwAlign(&B_00452170, METHOD_SIZE, 0x100, 0x10);
        }
    }
}

void bomb__static_initialization_and_destruction_0(s32, s32);

void func_0013BDD0(void) {
    bomb__static_initialization_and_destruction_0(1, 0xFFFF);
}
