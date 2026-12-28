#include "cvector.h"
extern "C" void CAry_Append(CARY *, const void *, int);
extern "C" int *Vector_Add(CVECTOR *pvec, const void *pvSrc)
{
    CARY *pary = &pvec->ary;
    CAry_Append(pary, pvSrc, 1);
    pvec->OnAdd(&pvec->ary.pb[pary->c - 1]);
    return &pvec->ary.pb[pary->c - 1];
}
