/* SPDX-License-Identifier: GPL-3.0-or-later */
/* CRVMC: what MinimizeRange hands its measure function GMeasureCrvU when FindCrvcClosestPointFromU looks for the point of a curve
   nearest to a position. */
#ifndef SLY2_CRVMEASURE_H
#define SLY2_CRVMEASURE_H
#include "types.h"
struct CRV;
struct CONSTR;

struct CRVMC {
    struct CRV *pcrv;
    struct CONSTR *pconstr; /* the constraint the distance is measured along, or 0 */
    QW pos;
};
#endif
