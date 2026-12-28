// SPDX-License-Identifier: GPL-3.0-or-later
// Typed by hand (make_data_files.py keeps this file)
// Retail .rodata 0X2A5630-0X2A5640 (piece rodata/new_17dd70). Its pointer-to-member constants are PMF (include/pmf.h): each reader copies one whole with
// an ldl/ldr pair (Splat labels its last byte, which split it in two) and passes it on: func_0017F5B0, SoHit_ResetState.
// The other globals are as make_data_files.py writes them.
#include "pmf.h"

#ifdef __mips__
// data-ok: typed from func_0017F5B0 (a pointer to member function, virtual, vtable index 0x53, vtable pointer at 0xc), retail's bytes at 0X2A5630
extern const PMF D_002A5630 = {0, 0x53, {delta2: 0xc}};
#else
// A host has no retail vtable records to index (index 0x53 is slot 82, SOHIT::Slot82(int): a PMF index is the slot plus 1), so the constant names a
// thunk that makes the virtual call: the callback queued by SoHit_QueueTouch (func_0017F5B0) runs it with the object and its argument.
#include "sohit.h"
static void CallSohitSlot82(SOHIT *psohit, int arg) { psohit->Slot82(arg); }
// data-ok: typed from func_0017F5B0 (the same constant on a host: a plain-function PMF naming a thunk for the virtual call to slot 82)
extern const PMF D_002A5630 = {0, -1, {(void (*)())CallSohitSlot82}};
#endif

// data-ok: typed from SoHit_ResetState (a pointer to member function, null), retail's bytes at 0X2A5638
extern const PMF D_002A5638 = {0, 0, {0}};
