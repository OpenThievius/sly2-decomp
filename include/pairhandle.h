/* SPDX-License-Identifier: GPL-3.0-or-later */
/* PairHandle, a counted pointer to a CPair (timedcall.h): the destructor drops the reference and, on the last one, frees the
   pair as retail's inline destructor does (CPairPtr_Destructor on `next`, CRef Decref, UnlinkPairNode, FreeSlotheapPv).
   Fourteen sources used to declare their own copy under this one name with different members; a host linker keeps one
   inline constructor per mangled name and ran it on the others' objects (#91, port report 2026-12-08). C++ only. */
#ifndef SLY2_PAIRHANDLE_H
#define SLY2_PAIRHANDLE_H
#include "slotheaps.h"
#include "slotheaps.h"
#include "timedcall.h"

struct SLOTHEAP;
void FreeSlotheapPv(SLOTHEAP *pslotheap, void *pv);
extern "C" {
void PairHandle_Init(struct PairHandle *, struct CPair *);
void PairHandle_Assign(struct CPair **, struct CPair *);
void CPairPtr_Destructor(struct CPair **, int);
void UnlinkPairNode(struct CPair *);
}

struct PairHandle {
    CPair *p;
    PairHandle() {} /* for a handle an out-parameter fills (PpairClone, BuildScriptElementCall) */
    PairHandle(CPair *pair) { PairHandle_Init(this, pair); }
    PairHandle(const PairHandle &); /* declared, never defined: it makes the handle a BLKmode aggregate in g++ 2.95, which gives it
                                       the 16-byte stack slot retail shows (docs/contributing/exceptions.md "Frames") */
    void operator=(CPair *pair) { PairHandle_Assign(&p, pair); }
    ~PairHandle()
    {
        CPair *held = p;
        if (held) {
            if (--held->cref == 0) {
                CPairPtr_Destructor(&held->next, 2);
                held->ref.Decref();
                UnlinkPairNode(held);
                FreeSlotheapPv(&B_004520A8, held);
            }
        }
    }
};

#endif
