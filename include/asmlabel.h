/* SPDX-License-Identifier: GPL-3.0-or-later */
/* SLY2_ASM_LABEL("name"): names the symbol a declaration refers to, so a C++ member or overload reaches the function that defines it
   under a plain name (CRef::Decref is the function CRef_Destruct) on every build. It is a rename, not code: the compiler emits no
   instruction for it, and the console build links the name to the same address as before. The label is written with the platform's
   user-label prefix (`_` on Mach-O, empty on ELF and on the PS2 compiler) because a compiler takes an asm label verbatim, while the
   definition of a C function gets the prefix. Used in headers only (a host's stager leaves out any unit that contains `asm`). C++ only. */
#ifndef SLY2_ASMLABEL_H
#define SLY2_ASMLABEL_H
#define SLY2_ASM_LABEL_STRING2(text) #text
#define SLY2_ASM_LABEL_STRING(text) SLY2_ASM_LABEL_STRING2(text)
#define SLY2_ASM_LABEL(name) asm(SLY2_ASM_LABEL_STRING(__USER_LABEL_PREFIX__) name)
#endif
