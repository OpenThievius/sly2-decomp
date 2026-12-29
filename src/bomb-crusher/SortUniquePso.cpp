#include "sly2.h"
extern "C" s32 func_0013B7A0(s32 arg0, s32 arg1);
extern "C" void qsort(void *, int, int, int (*)(const void *, const void *));
/* sorts the objects with func_0013B7A0 and drops the repeats */
extern "C" void SortUniquePso(void *unused, int *pcpso, int *apso)
{
    int cpso = *pcpso;
    if (cpso >= 2) {
        qsort(apso, cpso, 4, (int (*)(const void *, const void *))func_0013B7A0);
        int *ppsoLast = apso;
        int *ppsoEnd = apso + cpso;
        for (int *ppsoNext = apso; ppsoNext < ppsoEnd; ppsoNext++) {
            if (*ppsoLast != *ppsoNext) {
                ppsoLast++;
                *ppsoLast = *ppsoNext;
            }
        }
        *pcpso = (int)(ppsoLast - apso) + 1;
    }
}
