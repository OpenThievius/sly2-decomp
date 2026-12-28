// SPDX-License-Identifier: GPL-3.0-or-later
#include "alo.h"
#include "xf.h"
extern int B_004437A0;
extern XF *B_004437A8[];
/* the bits of a transform reference that say whose transforms its index counts */
#define XFREF_KIND_MASK 0x3000
#define XFREF_Alo 0
#define XFREF_Parent 0x1000
#define XFREF_Pushed 0x2000 /* the transform on top of the stack func_0022D670 pushes to */

extern "C" XF *PxfFromRef(unsigned ref, ALO *parent, ALO *alo)
{
    XF *result = 0;
    switch ((int)(ref & XFREF_KIND_MASK)) {
    case XFREF_Alo:
        if (alo != 0)
            result = alo->axf + ref;
        break;
    case XFREF_Parent:
        ref &= 0xFFFF0FFF;
        result = parent->axf + ref;
        break;
    case XFREF_Pushed:
        result = B_004437A8[B_004437A0 - 1];
        break;
    }
    return result;
}
