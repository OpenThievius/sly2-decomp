/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The curves an ASEG channel drives a transform with, by what they give. Each kind is a class of its own (the vtable at offset 0, as ASEGANIM's in
   asega.h) and the kinds differ from slot 2 on: a rotation curve fills the transform's goal, a scalar curve gives one value and its rate, and a
   position curve gives a vector and its rate through slot 3, which is ASEGANIM::GetValues. The channel and the act hold every kind as an
   ASEGANIM pointer; the reader knows which it is. Names ours. C++ only. */
#ifndef SLY2_ANIMCURVES_H
#define SLY2_ANIMCURVES_H
#include "types.h"

struct XF;

struct ROTATIONCURVE {
    virtual void Slot1();
    virtual void SetRotationGoal(struct XF *pxf); /* 2: GetActsegRotationGoal, EvaluateAcsb (a blend of rotation curves asks each of its entries) */
};

struct SCALARCURVE {
    virtual void Slot1();
    virtual void GetValue(f32 t, f32 svt, f32 *pg, f32 *pdg); /* 2: SolveIkLimb samples a limb's twist, EvaluateAcgbl the entries of a blend */
};
#endif
