#include "asega.h"
#include "alo.h"
extern "C" ASEGA* PasegaFindAseg__FP4ASEGP3ALO(ASEG* aseg, ALO* alo) {
    VECTOR local;
    for (ASEGA* asega = (ASEGA*)aseg->dlAsega.head; asega; asega = asega->pasegaNext)
        if (asega->paloRoot == alo) return asega;
    return 0;
}
