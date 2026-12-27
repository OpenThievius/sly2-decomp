#include "sly2.h"
extern "C" s32 func_0013B7A0();
extern "C" void qsort(void *, int, int, int (*)(const void *, const void *));
/* sorts the objects with func_0013B7A0 and drops the repeats */
void SortUniquePso(void *unused, int *pcpso, int *apso)
{
    int cpso = *pcpso;
    if (cpso >= 2) {
        qsort(apso, cpso, 4, (int (*)(const void *, const void *))func_0013B7A0);
        int *psoLast = apso;
        int *psoEnd = apso + cpso;
        for (int *psoNext = apso; psoNext < psoEnd; psoNext++) {
            if (*psoLast != *psoNext) {
                psoLast++;
                *psoLast = *psoNext;
            }
        }
        *pcpso = (int)(psoLast - apso) + 1;
    }
}
