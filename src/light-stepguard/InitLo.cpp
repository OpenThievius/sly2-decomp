// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "types.h"
#include "so.h"
#include "lo.h"
extern SW B_003DD490;
extern "C" {
void func_001A5448(LO *, void **, LO ***);
void InsertDlEntryBefore(void *, LO *, LO *);
}
extern "C" void InitLo__FP2LO(LO *plo)
{
    void *pdl;
    LO **ppfirst;
    SO *pparent = plo->psoParent;
    plo->radius = 1.0e10f;
    u64 grf = plo->grfo;
    grf |= 0xFUL << 48;
    grf &= ~(0xFUL << 52);
    grf |= 2UL << 52; /* freeze mode 2 */
    plo->grfo = grf;
    plo->grfoBytes.grfzon = 0xFF;
    if (pparent != 0) {
        plo->proot = pparent->proot;
        unsigned bit = (unsigned)(pparent->grfo >> 60) & 1;
        plo->grfo = (plo->grfo & ~LO_GRFO_IN_HIERARCHY) | ((u64)bit << 60);
    } else {
        func_001A53A0(plo);
        plo->grfo |= LO_GRFO_IN_HIERARCHY;
    }
    plo->grfSw = 0x21;
    SCOPE *pscope;
    if (plo->psoParent)
        pscope = plo->psoParent->pscope;
    else
        pscope = B_003DD490.pscopeDefault;
    plo->pscope = pscope;
    func_001A5448(plo->psoParent, &pdl, &ppfirst);
    InsertDlEntryBefore(pdl, *ppfirst, plo);
}
