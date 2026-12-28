// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"
#include "goals.h"
extern "C" {
struct Element { char bytes[0x20]; };
struct Holder {
    NEWBASIC basic;
    u8 unknown_0x10[0x50];
    Element elements[6];
};
extern char D_002D5120[];
void ClearGoalTarget(GOALTARGET *);
Holder *func_00112B30(void) {
    Holder *holder = (Holder *)__builtin_new(0x160);
    holder->basic.field_0x0 = 0;
    holder->basic.psidebag = 0;
    holder->basic.pvtbl = D_002D5120;
    Element *element = holder->elements;
    for (int remaining = 5; remaining != -1; remaining--, element++) {
        ClearGoalTarget((GOALTARGET *)element);
    }
    return holder;
}
}
