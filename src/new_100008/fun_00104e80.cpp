// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "so.h"
#include "refsplice.h"
/* An SO subclass of unknown class: Slot78 takes an object and a vector. */
struct SO_104E80 : SO {
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78(int pobject, VECTOR *pvec);
};
extern const ARGTYPES<2> RO_002A3BF0;
extern "C" CRef func_00104E80(SO_104E80 *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3BF0;
    int pobject;
    VECTOR vec;
    RefSetArgsFromSplice(2, args, &aotyp, &pobject, &vec);
    CRef ref;
    ref.SetTag(TAGK_Void);
    object->Slot78(pobject, &vec);
    return ref;
}
