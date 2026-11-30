/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Where the EE's addresses enter the code, named so a host port can replace each in one place. On the console every macro is
   the plain cast retail's code does, so the bytes do not change (docs/PRESERVATION_AND_PORT.md). C and C++.
   EE_REGISTER(type, address): a hardware register (0x10000000-0x12001FFF: the timers, DMA channels, GIF, VIF, GS privileged
   registers). The type carries the qualifier retail's code has: volatile where it reads and writes through volatile,
   plain where it does not. A host cannot map those addresses and points the macro into a block of its own memory.
   DMA_ADDRESS(p): a pointer on its way into a DMA tag or a transfer call. A tag holds 31 bits, so a 64-bit host translates
   at this boundary through a table of registered regions.
   EE_UNCACHED(p): the uncached alias (0x20000000) of a main-memory address.
   EE_PHYSICAL(address): the 28-bit physical address of a main-memory address, which is what a DMA channel's address register and a
   transfer call take (retail masks with 0x0FFFFFFF; the macro takes the same integer expression the site has). A host that keeps
   pointers wider than 32 bits translates here instead of truncating. */
#ifndef SLY2_EE_H
#define SLY2_EE_H
#include "types.h"

#ifndef EE_REGISTER
#define EE_REGISTER(type, address) (*(type *)(address))
#endif
#ifndef DMA_ADDRESS
#define DMA_ADDRESS(pointer) ((sptr)(pointer))
#endif
#ifndef EE_UNCACHED
#define EE_UNCACHED(pointer) ((uptr)(pointer) | 0x20000000)
#endif
#ifndef EE_PHYSICAL
#define EE_PHYSICAL(address) ((address) & 0x0FFFFFFF)
#endif
#endif
