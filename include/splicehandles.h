/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Counted pointers to Splice's garbage-collected nodes (splicenodes.h), the form an out-parameter fills: func_00257430, func_00257038 and
   func_00257058 store a node in one and count it; VarbClone, PprocClone and PframeClone return one through their first argument. The
   functions that use these release the node by hand; pairhandle.h's PairHandle is the pair's, with the release in its destructor.
   The declared copy constructor makes each a BLKmode aggregate in g++ 2.95, so it takes a 16-byte stack slot of its own as in retail
   (docs/contributing/exceptions.md "Frames"). Names ours. C++ only. */
#ifndef SLY2_SPLICEHANDLES_H
#define SLY2_SPLICEHANDLES_H
#include "splicenodes.h"

struct VARBHANDLE {
    VARB *p;
    VARBHANDLE() {}
    VARBHANDLE(const VARBHANDLE &);
};

struct FRAMEHANDLE {
    CFrame *p;
    FRAMEHANDLE() {}
    FRAMEHANDLE(const FRAMEHANDLE &);
};

struct PROCHANDLE {
    CProc *p;
    PROCHANDLE() {}
    PROCHANDLE(const PROCHANDLE &);
};

/* a counted pointer that holds a new lambda until the value it is given to counts it, and drops its reference itself */
extern "C" void CProc_DeletingDestructor(CProc *, int);
struct PROCPTR {
    CProc *p;
    PROCPTR() {}
    PROCPTR(const PROCPTR &);
    ~PROCPTR()
    {
        CProc *held = p;
        if (held && --held->node.cref == 0)
            CProc_DeletingDestructor(held, 3);
    }
};
#endif
