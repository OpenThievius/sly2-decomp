/* SPDX-License-Identifier: GPL-3.0-or-later */
/* RefSetArgsFromSplice, the function (0x201360, defined in src/spliceobj/RefGetOption_file.cpp as RefSetArgsFromSplice__FiP4CRefP4OTYPe) that
   a Splice binding calls to read its arguments: the number of arguments, the argument CRefs, the table of their types and a pointer per
   argument. It returns the result CRef by value. One declaration for every binding, named after the definition (include/asmlabel.h).
   ARGTYPES is that table: one type code per argument, copied to the stack from the binding's constant before the call. C++ only. */
#ifndef SLY2_REFSPLICE_H
#define SLY2_REFSPLICE_H
#include "cref.h"
#include "asmlabel.h"

template <int count>
struct ARGTYPES {
    s32 types[count];
};

CRef RefSetArgsFromSplice(int cref, CRef *aref, const void *aotyp, ...) SLY2_ASM_LABEL("RefSetArgsFromSplice__FiP4CRefP4OTYPe");
#endif
