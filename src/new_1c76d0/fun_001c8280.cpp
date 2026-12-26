// SPDX-License-Identifier: GPL-3.0-or-later
#include "po.h"
#include "keypad.h"

extern "C" void InitPo(PO *po);

// Tag test of the word at +0x40: true when bit 0 is clear (the word is a pointer).
static inline bool FIsPointer(int flags) { return (flags & 1) == 0; }

// Retail: InitPo(po), then +0x1F0 = 0x7B and six fields = -1, and bit 2 set
// in the tagged word at +0x40 (through the pointer when bit 0 is clear, in
// place otherwise). The test is `xori 1; andi 1; beqz` with the andi
// scheduled two slots after the xori: the tag test is a bool returned by an
// inline helper. A direct `(flags & 1) == 0` gives andi + bnez, and the
// open-coded `(flags ^ 1) & 1` keeps the andi right after the xori (score 2).
extern "C" void func_001C8280(KEYPAD *po)
{
    InitPo(po);
    po->field_0x1F0 = 0x7B;
    po->streamA = -1;
    po->streamClue = -1;
    po->streamB = -1;
    po->gadget = -1;
    po->state = -1;
    po->cnt = -1;
    int flags = po->grfSw;
    if (FIsPointer(flags)) {
        po->pgrfentry->grf |= 2;
    } else {
        po->grfSw = flags | 2;
    }
}
