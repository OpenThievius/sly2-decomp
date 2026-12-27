#include "sly2.h"
#include "pzo_hide.h"
extern "C" int FAddRsmg__FP4RSMGiPii3OIDN24(void *, RSMG *, int, s32 *, int, int, int, int);
extern char B_003DD490[];
extern "C" int AttachPt_FAddRsmg(ATTACHPT *pattach, int arg1, int arg2, int arg3) {
    return FAddRsmg__FP4RSMGiPii3OIDN24(B_003DD490, pattach->arsmg, 4, &pattach->crsmg, 1, arg1, arg2, arg3);
}
