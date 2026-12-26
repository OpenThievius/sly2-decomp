/* SPDX-License-Identifier: GPL-3.0-or-later */
/* CStackFrame, the scope of the allocator stack as a class (stackframe.h has the two calls and the story): what PvAllocStack takes while one is
   alive is released with it. Its 0x10 bytes are the state the constructor saves. For the sources whose object calls the constructor and the
   destructor by their C names. C++ only. */
#ifndef SLY2_STACKSCOPE_H
#define SLY2_STACKSCOPE_H
#include "stackframe.h"

struct CStackFrame {
    char unknown_0x0[0x10];
    CStackFrame() { CStackFrame_Construct(this); }
    ~CStackFrame() { CStackFrame_Destructor(this, 2); }
};
#endif
