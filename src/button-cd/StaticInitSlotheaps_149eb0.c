#include "nodeheaps.h"
#include "types.h"

typedef struct SLOTHEAP SLOTHEAP;

void StaticInitSlotheaps_149eb0(s32 arg0, s32 arg1) {

    if ((arg1 == 0xFFFF) && (arg0 != 0)) {
        UseNodeSlotheaps();
    }
}
