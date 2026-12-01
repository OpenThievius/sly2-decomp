// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "dzg.h"
#include "xp.h"
#include "vu0inline.h"

void AppendDlEntry(DL *, DZ *);

/* what DZG::axpd holds (0x60 bytes each, one per contact): one reader, no header; 0x54 points at an array of directions, one per
   index of the XP (XP::ixp) */
struct DZGXPVIEW {
    u8 unknown_0x0[0x54];
    /* 0x54 */ QW *adirection;
    u8 unknown_0x58[8];
};

/* Fills the new inequality's row entry for every earlier inequality that has a row: the dot product of the impulse (arg 3, XPARG) with
   the direction of its contact for that index, stored at index cdz; then lists the new one as uncategorised and counts it. The
   mangled name carries two parameters, retail's code reads a third (a2). */
extern "C" void AppendDzgDz__FP3DZGP2DZ(DZG *pdzg, DZ *pdz, XPARG *pxparg)
{
    int idir = pxparg->pxp->ixp;
    int idz = 0;
    f32 *row;
    if (pdzg->cdz > 0) {
        do {
            row = pdzg->adz[idz].row;
            if (row != 0) {
                DZGXPVIEW *pview = (DZGXPVIEW *)pdzg->axpd + idz;
                ((u32 *)row)[pdzg->cdz] = VectorWordX(DotProduct(pxparg->impulse, pview->adirection[idir]));
            }
            idz++;
        } while (idz < pdzg->cdz);
    }
    AppendDlEntry(&pdzg->dlUncat, pdz);
    pdzg->cdz++;
}
